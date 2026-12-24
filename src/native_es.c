#include "vmar_lss_multilingue/native_es.h"
#include "vmar_lss_expansion/expansion.h"
#include "vmar_lss_pln/alcance.h"
#include <stdlib.h>
#include <string.h>
struct lss_mlng_es_result {lss_mlng_es_metrics metrics;lss_mlng_signature *items;};
static const char *concept(const char *word,int verb){
 const lss_mlng_profile *p=lss_es_profile();
 for(size_t i=0;i<p->entry_count;i++){
  const lss_mlng_entry *e=&p->entries[i];
  if((verb?e->pos==LSS_MLNG_VERB:e->pos==LSS_MLNG_NOUN)&&
    (!strcmp(e->form,word)||!strcmp(e->lemma,word)))return verb?e->relation:e->concept;
 }
 return "";
}
void lss_mlng_es_free(lss_mlng_es_result *r){if(r){free(r->items);free(r);}}
lss_mlng_status lss_mlng_es_native(const lss_es_bundle *es,const char *id,const char *source,
 const char *question,unsigned context,lss_mlng_es_result **out){
 if(!out)return LSS_MLNG_ARGUMENT;*out=NULL;
 if(!es||!id||!*id||!source||!question)return LSS_MLNG_ARGUMENT;
 if(vmar_lss_utf8_validate(source,strlen(source))!=VMAR_LSS_OK||
    vmar_lss_utf8_validate(question,strlen(question))!=VMAR_LSS_OK)return LSS_MLNG_UTF8;
 lss_lex_engine *lex=NULL;lss_pln_engine *pln=NULL;lss_pln_analysis *pa=NULL;
 lss_udtmt_unit *udt=NULL;lss_atx_unit *atx=NULL;lss_exp_engine *exp=NULL;
 lss_exp_result *er=NULL;lss_mlng_es_result *r=NULL;size_t *clauses=NULL;
 lss_mlng_status st=LSS_MLNG_CONTRACT;
 if(lss_lex_create(es,LSS_LEX_LEGACY_ES,&lex)||lss_pln_create(lex,es,&pln)||
    lss_pln_analyze(pln,source,question,&pa)||lss_udtmt_create(source,pa,&udt)||
    lss_atx_create(source,id,udt,&atx)||lss_exp_create(es,&exp)||
    lss_exp_analyze(exp,source,question,pa,atx,&er))goto done;
 r=calloc(1,sizeof *r);if(!r){st=LSS_MLNG_MEMORY;goto done;}
 size_t n=pa->lexical->count,k=lss_exp_candidate_count(er);
 if(n>4096){st=LSS_MLNG_CONTRACT;goto done;}
 clauses=n?calloc(n,sizeof *clauses):NULL;
 r->items=k?calloc(k,sizeof *r->items):NULL;
 if((n&&!clauses)||(k&&!r->items)){st=LSS_MLNG_MEMORY;goto done;}
 size_t clause=0;
 for(size_t i=0;i<n;i++){
  if(i){size_t a=pa->lexical->items[i-1].end,b=pa->lexical->items[i].start;
   for(size_t j=a;j<b;j++)if(strchr(".!?;:\n",source[j])){clause++;break;}}
  clauses[i]=clause;
 }
 r->metrics.lexical_tokens=n;r->metrics.pln_edges=pa->edge_count;
 r->metrics.udt_relations=udt->relation_count;r->metrics.exp_candidates=k;
 for(size_t i=0;i<k;i++){
  const lss_exp_candidate *c=lss_exp_candidate_at(er,i);
  const char *a=concept(c->origin,0),*b=concept(c->destination,0),*op=concept(c->operator_name,1);
  lss_mlng_signature s={a,op,b,"unknown","unknown","lss.es.native.h19",
                         {c->start,c->end},0};
  size_t pred=SIZE_MAX,matches=0;
  for(size_t j=0;j<n;j++){
   const lss_lex_result *t=&pa->lexical->items[j];
   if(t->start>=c->start&&t->end<=c->end&&!strcmp(t->normalized,c->operator_name)&&
      t->category&&!strcmp(t->category,"verbo")){pred=j;matches++;}
  }
  lss_h15_result h;
  if(c->validation!=LSS_EXP_REJECTED&&*op&&matches==1&&
     lss_pln_h15_analyze(pa,source,id,clauses,n,pred,context,&h)==LSS_H15_OK&&
     h.decision!=LSS_H15_ABSTAIN&&h.polarity!=LSS_H15_POL_UNKNOWN&&
     (h.modality==LSS_H15_MODAL_NONE||h.modality==LSS_H15_POSSIBLE)){
   /* H08 may include a negation/modal in its raw subject. Reproject only
      unique curated nouns in the same clause, within the candidate span. */
   if(!*a||!*b){
    const char *left="",*right="";size_t nl=0,nr=0;
    for(size_t j=0;j<n;j++){
     const lss_lex_result *t=&pa->lexical->items[j];
     if(j==pred||clauses[j]!=clauses[pred]||t->start<c->start||t->end>c->end||
        (j<pred?pred-j:j-pred)>5)continue;
     const char *v=concept(t->normalized,0);if(!*v)continue;
     if(j<pred){left=v;nl++;}else{right=v;nr++;}
    }
    if(!*a&&nl==1)a=left;
    if(!*b&&nr==1)b=right;
   }
   if(*a&&*b){
    s.subject=a;s.object=b;
    s.polarity=h.polarity==LSS_H15_NEGATIVE?"negative":"positive";
    s.modality=h.modality==LSS_H15_POSSIBLE?"possible":"asserted";
    s.resolved=1;r->metrics.mapped++;
   }
  }
  if(!s.resolved)r->metrics.unresolved++;
  r->items[i]=s;
 }
 *out=r;r=NULL;st=LSS_MLNG_OK;
done:
 free(clauses);lss_mlng_es_free(r);lss_exp_result_free(er);lss_exp_free(exp);
 lss_atx_free(atx);lss_udtmt_free(udt);lss_pln_analysis_free(pa);
 lss_pln_free(pln);lss_lex_free(lex);return st;
}
lss_mlng_es_metrics lss_mlng_es_get_metrics(const lss_mlng_es_result *r){
 return r?r->metrics:(lss_mlng_es_metrics){0};
}
size_t lss_mlng_es_signature_count(const lss_mlng_es_result *r){return r?r->metrics.exp_candidates:0;}
lss_mlng_status lss_mlng_es_signature_at(const lss_mlng_es_result *r,size_t i,lss_mlng_signature *out){
 if(!r||!out||i>=r->metrics.exp_candidates)return LSS_MLNG_ARGUMENT;
 *out=r->items[i];return LSS_MLNG_OK;
}

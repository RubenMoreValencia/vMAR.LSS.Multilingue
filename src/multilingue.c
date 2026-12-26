#include "vmar_lss_multilingue/multilingue.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
struct lss_mlng_result {
 vmar_lss_document *doc;lss_mlng_token *tokens;size_t n;
 size_t **alternatives;lss_mlng_unresolved *unresolved;size_t nu;
 char *intent;char **concepts;
};
static char *dupstr(const char *s){size_t n=strlen(s)+1;char *p=malloc(n);if(p)memcpy(p,s,n);return p;}
static char *normalize(const char *,size_t,int);
static int utf(const char *s,int required){return s&&(!required||*s)&&vmar_lss_utf8_validate(s,strlen(s))==VMAR_LSS_OK;}
lss_mlng_status lss_mlng_validate_profile(const lss_mlng_profile *p){
 if(!p||!p->entries||!p->entry_count||(!p->cues&&p->cue_count)||!p->window||p->window>32||
    p->order<LSS_MLNG_SVO||p->order>LSS_MLNG_VSO||(p->fold_spanish_accents!=0&&p->fold_spanish_accents!=1))return LSS_MLNG_ARGUMENT;
 vmar_lss_catalog *cat=NULL;
 if(vmar_lss_catalog_create(&cat)!=VMAR_LSS_OK)return LSS_MLNG_MEMORY;
 vmar_lss_status st=vmar_lss_catalog_add(cat,&p->contract);vmar_lss_catalog_free(cat);
 if(st!=VMAR_LSS_OK)return st==VMAR_LSS_MEMORY?LSS_MLNG_MEMORY:LSS_MLNG_CONTRACT;
 for(size_t i=0;i<p->entry_count;i++){
  const lss_mlng_entry *e=&p->entries[i];
  if(!utf(e->form,1)||!utf(e->lemma,1)||!utf(e->features,0)||!utf(e->concept,0)||!utf(e->relation,0)||
     e->pos<LSS_MLNG_OTHER||e->pos>LSS_MLNG_PARTICLE||(e->flags&~7u)||
     (*e->relation&&e->pos!=LSS_MLNG_VERB)||strchr(e->form,' '))return LSS_MLNG_CONTRACT;
  char *canonical=normalize(e->form,strlen(e->form),p->fold_spanish_accents);
  if(!canonical)return LSS_MLNG_MEMORY;
  int same=!strcmp(canonical,e->form);free(canonical);if(!same)return LSS_MLNG_CONTRACT;
  for(size_t j=0;j<i;j++)if(!strcmp(e->form,p->entries[j].form)&&!strcmp(e->lemma,p->entries[j].lemma)&&e->pos==p->entries[j].pos&&
   !strcmp(e->features,p->entries[j].features)&&!strcmp(e->concept,p->entries[j].concept)&&!strcmp(e->relation,p->entries[j].relation)&&e->flags==p->entries[j].flags)return LSS_MLNG_CONTRACT;
 }
 for(size_t i=0;i<p->cue_count;i++){
  if(!utf(p->cues[i].phrase,1)||!utf(p->cues[i].intent,1))return LSS_MLNG_CONTRACT;
  char *canonical=normalize(p->cues[i].phrase,strlen(p->cues[i].phrase),p->fold_spanish_accents);
  if(!canonical)return LSS_MLNG_MEMORY;
  int same=!strcmp(canonical,p->cues[i].phrase);free(canonical);if(!same)return LSS_MLNG_CONTRACT;
 }
 return LSS_MLNG_OK;
}
/* Decode only after UTF-8 validation. Latin letters and combining marks are
   supported; other scripts require a new tokenizer policy. */
static uint32_t decode(const unsigned char *s,size_t *n){
 unsigned c=s[0];if(c<128){*n=1;return c;}
 if(c<224){*n=2;return ((c&31u)<<6)|(s[1]&63u);}
 if(c<240){*n=3;return ((c&15u)<<12)|((s[1]&63u)<<6)|(s[2]&63u);}
 *n=4;return ((c&7u)<<18)|((s[1]&63u)<<12)|((s[2]&63u)<<6)|(s[3]&63u);
}
static int letter(uint32_t c){return (c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>=0xc0&&c<=0xff&&c!=0xd7&&c!=0xf7);}
static int word(uint32_t c){return letter(c)||(c>='0'&&c<='9')||c=='_'||(c>=0x300&&c<=0x36f);}
static size_t encode(uint32_t c,char *p){
 if(c<128){p[0]=(char)c;return 1;}if(c<2048){p[0]=(char)(0xc0|(c>>6));p[1]=(char)(0x80|(c&63));return 2;}
 if(c<65536){p[0]=(char)(0xe0|(c>>12));p[1]=(char)(0x80|((c>>6)&63));p[2]=(char)(0x80|(c&63));return 3;}
 p[0]=(char)(0xf0|(c>>18));p[1]=(char)(0x80|((c>>12)&63));p[2]=(char)(0x80|((c>>6)&63));p[3]=(char)(0x80|(c&63));return 4;
}
static uint32_t lower(uint32_t c,int fold){
 if(c>='A'&&c<='Z')return c+32;
 if(c>=0xc0&&c<=0xde&&c!=0xd7)c+=32;
 if(fold)switch(c){case 0xe1:return 'a';case 0xe9:return 'e';case 0xed:return 'i';
 case 0xf3:return 'o';case 0xfa:case 0xfc:return 'u';default:break;}
 if(c==0x2019)return '\'';
 return c;
}
static char *normalize(const char *s,size_t n,int fold){
 char *p=malloc(n+1);if(!p)return NULL;size_t w=0;
 for(size_t i=0;i<n;){size_t k;uint32_t c=decode((const unsigned char*)s+i,&k);i+=k;c=lower(c,fold);w+=encode(c,p+w);}
 p[w]=0;return p;
}
static int boundary(const char *s,size_t a,size_t b){
 for(size_t i=a;i<b;i++)if(strchr(".!?;:\n",s[i]))return 1;
 return 0;
}
static int resolved(const lss_mlng_result *r,const lss_mlng_profile *p,size_t i,lss_mlng_pos pos){
 return i<r->n&&r->tokens[i].entry_index!=LSS_MLNG_NONE&&p->entries[r->tokens[i].entry_index].pos==pos;
}
static int nominal(const lss_mlng_result *r,const lss_mlng_profile *p,size_t i){
 return resolved(r,p,i,LSS_MLNG_NOUN)||resolved(r,p,i,LSS_MLNG_PRONOUN);
}
static int blocked(const lss_mlng_result *r,const lss_mlng_profile *p,size_t i){
 size_t k=r->tokens[i].entry_index;return k!=LSS_MLNG_NONE&&(p->entries[k].flags&LSS_MLNG_BOUNDARY);
}
static size_t seek(const lss_mlng_result *r,const lss_mlng_profile *p,size_t pred,int dir,size_t skip){
 size_t found=0;
 for(size_t d=1;d<=p->window;d++){
  if((dir<0&&d>pred)||(dir>0&&d>=r->n-pred))break;
  size_t i=dir<0?pred-d:pred+d;
  if(r->tokens[i].clause!=r->tokens[pred].clause||blocked(r,p,i)||resolved(r,p,i,LSS_MLNG_VERB))break;
  if(nominal(r,p,i)&&found++==skip)return i;
 }return LSS_MLNG_NONE;
}
static void token_id(char *s,size_t n,size_t i){snprintf(s,n,"t%zu",i+1);}
static const char *pos_name(lss_mlng_pos p){
 static const char *names[]={"other","noun","pronoun","verb","aux","particle"};return names[p];
}
static lss_mlng_status tokenize(lss_mlng_result *r,const lss_mlng_profile *p,const char *s){
 size_t n=strlen(s),i=0,clause=0,last=0;
 while(i<n){
  size_t k;uint32_t c=decode((const unsigned char*)s+i,&k);
  if(!word(c)||(c>=0x300&&c<=0x36f)){i+=k;continue;}
  size_t a=i;i+=k;
  while(i<n){
   c=decode((const unsigned char*)s+i,&k);
   if(word(c)){i+=k;continue;}
   if((c=='\''||c==0x2019)&&i+k<n){
    size_t z;uint32_t next=decode((const unsigned char*)s+i+k,&z);
    if(letter(next)){i+=k;continue;}
   }break;
  }
  if(boundary(s,last,a))clause++;
  if(r->n>=SIZE_MAX/sizeof(*r->tokens)-1)return LSS_MLNG_MEMORY;
  lss_mlng_token *ts=realloc(r->tokens,(r->n+1)*sizeof *ts);if(!ts)return LSS_MLNG_MEMORY;r->tokens=ts;
  size_t **as=realloc(r->alternatives,(r->n+1)*sizeof *as);if(!as)return LSS_MLNG_MEMORY;r->alternatives=as;
  char *norm=normalize(s+a,i-a,p->fold_spanish_accents);if(!norm)return LSS_MLNG_MEMORY;
  size_t count=0;for(size_t j=0;j<p->entry_count;j++)if(!strcmp(norm,p->entries[j].form))count++;
  size_t *alts=count?malloc(count*sizeof *alts):NULL;
  if(count&&!alts){free(norm);return LSS_MLNG_MEMORY;}
  size_t z=0;for(size_t j=0;j<p->entry_count;j++)if(!strcmp(norm,p->entries[j].form))alts[z++]=j;
  r->tokens[r->n]=(lss_mlng_token){{a,i},norm,count,count==1?alts[0]:LSS_MLNG_NONE,clause};
  r->alternatives[r->n]=alts;r->n++;last=i;
 }
 return LSS_MLNG_OK;
}
static int cue_matches(const lss_mlng_result *q,const char *phrase){
 const char *p=phrase;
 for(size_t i=0;i<q->n;i++){
  const char *x=p;size_t j=i;int ok=1;
  while(*x){
   const char *end=strchr(x,' ');size_t len=end?(size_t)(end-x):strlen(x);
   if(!len||j>=q->n||strlen(q->tokens[j].normalized)!=len||memcmp(q->tokens[j].normalized,x,len)){ok=0;break;}
   j++;if(!end)break;x=end+1;
  }if(ok)return 1;
 }
 return 0;
}
static size_t min_size(size_t a,size_t b){return a<b?a:b;}
static size_t max_size(size_t a,size_t b){return a>b?a:b;}
static lss_mlng_status add_relation(lss_mlng_result *r,const lss_mlng_profile *p,size_t pred){
 size_t sub=LSS_MLNG_NONE,obj=LSS_MLNG_NONE;
 if(p->order==LSS_MLNG_SVO){sub=seek(r,p,pred,-1,0);obj=seek(r,p,pred,1,0);}
 else if(p->order==LSS_MLNG_SOV){obj=seek(r,p,pred,-1,0);sub=seek(r,p,pred,-1,1);}
 else {sub=seek(r,p,pred,1,0);obj=seek(r,p,pred,1,1);}
 if(sub==LSS_MLNG_NONE||obj==LSS_MLNG_NONE){
  if(r->nu>=SIZE_MAX/sizeof(*r->unresolved)-1)return LSS_MLNG_MEMORY;
  lss_mlng_unresolved *u=realloc(r->unresolved,(r->nu+1)*sizeof *u);
  if(!u)return LSS_MLNG_MEMORY;
  r->unresolved=u;int ambiguous=0;
  for(size_t i=0;i<r->n;i++)if(r->tokens[i].clause==r->tokens[pred].clause&&r->tokens[i].alternatives>1)ambiguous=1;
  r->unresolved[r->nu++]=(lss_mlng_unresolved){pred,sub==LSS_MLNG_NONE,obj==LSS_MLNG_NONE,ambiguous};
  return LSS_MLNG_OK;
 }
 unsigned flags=0;size_t start=min_size(r->tokens[sub].span.start,r->tokens[obj].span.start);
 size_t end=max_size(r->tokens[sub].span.end,r->tokens[obj].span.end);
 start=min_size(start,r->tokens[pred].span.start);end=max_size(end,r->tokens[pred].span.end);
 for(size_t d=1;d<=p->window&&d<=pred;d++){
  size_t i=pred-d;if(r->tokens[i].clause!=r->tokens[pred].clause||blocked(r,p,i)||resolved(r,p,i,LSS_MLNG_VERB))break;
  size_t k=r->tokens[i].entry_index;
  if(k!=LSS_MLNG_NONE){unsigned f=p->entries[k].flags;
   if(f&(LSS_MLNG_NEG|LSS_MLNG_MODAL)){flags|=f;start=min_size(start,r->tokens[i].span.start);}
  }
 }
 char sid[40],pid[40],oid[40],rid[40],did[40];
 token_id(sid,sizeof sid,sub);token_id(pid,sizeof pid,pred);token_id(oid,sizeof oid,obj);
 size_t n=vmar_lss_relation_count(r->doc)+1;snprintf(rid,sizeof rid,"r%zu",n);
 const char *producer=p->contract.id;
 vmar_lss_span span={start,end};
 vmar_lss_relation rel={rid,sid,pid,oid,p->entries[r->tokens[pred].entry_index].relation,
  flags&LSS_MLNG_NEG?"negative":"positive",flags&LSS_MLNG_MODAL?"possible":"asserted",producer,span};
 vmar_lss_status st=vmar_lss_relation_add(r->doc,&rel);
 if(st!=VMAR_LSS_OK)return st==VMAR_LSS_MEMORY?LSS_MLNG_MEMORY:LSS_MLNG_CONTRACT;
 const char *targets[]={sid,oid};size_t indexes[]={sub,obj};const char *types[]={"nsubj","obj"};
 for(size_t j=0;j<2;j++){
  snprintf(did,sizeof did,"d%zu_%zu",n,j+1);
  vmar_lss_span ds={min_size(r->tokens[pred].span.start,r->tokens[indexes[j]].span.start),
   max_size(r->tokens[pred].span.end,r->tokens[indexes[j]].span.end)};
  vmar_lss_dependency dep={did,pid,targets[j],types[j],producer,ds};
  st=vmar_lss_dependency_add(r->doc,&dep);
  if(st!=VMAR_LSS_OK)return st==VMAR_LSS_MEMORY?LSS_MLNG_MEMORY:LSS_MLNG_CONTRACT;
 }
 return LSS_MLNG_OK;
}
void lss_mlng_free(lss_mlng_result *r){
 if(!r)return;
 for(size_t i=0;i<r->n;i++){free((void*)r->tokens[i].normalized);free(r->alternatives[i]);}
 if(r->concepts){for(size_t i=0;i<r->n;i++)free(r->concepts[i]);free(r->concepts);}
 free(r->tokens);free(r->alternatives);free(r->unresolved);free(r->intent);vmar_lss_document_free(r->doc);free(r);
}
lss_mlng_status lss_mlng_analyze(const lss_mlng_profile *p,const char *id,const char *source,const char *question,lss_mlng_result **out){
 if(!out)return LSS_MLNG_ARGUMENT;
 *out=NULL;if(!id||!*id||!source||!question)return LSS_MLNG_ARGUMENT;
 lss_mlng_status st=lss_mlng_validate_profile(p);if(st!=LSS_MLNG_OK)return st;
 if(!utf(id,1)||!utf(source,0)||!utf(question,0))return LSS_MLNG_UTF8;
 lss_mlng_result *r=calloc(1,sizeof *r),q={0};
 if(!r)return LSS_MLNG_MEMORY;
 vmar_lss_status ds=vmar_lss_document_create(id,p->contract.language,source,&r->doc);
 if(ds!=VMAR_LSS_OK){st=ds==VMAR_LSS_MEMORY?LSS_MLNG_MEMORY:LSS_MLNG_CONTRACT;goto fail;}
 st=tokenize(r,p,source);if(st!=LSS_MLNG_OK)goto fail;
 st=tokenize(&q,p,question);if(st!=LSS_MLNG_OK)goto fail;
 if(r->n){
  r->concepts=calloc(r->n,sizeof *r->concepts);if(!r->concepts){st=LSS_MLNG_MEMORY;goto fail;}
  for(size_t i=0;i<r->n;i++){
   size_t k=r->tokens[i].entry_index;
   r->concepts[i]=dupstr(k==LSS_MLNG_NONE?"":p->entries[k].concept);
   if(!r->concepts[i]){st=LSS_MLNG_MEMORY;goto fail;}
  }
 }
 const char *intent="undetermined";unsigned priority=0;int found=0;
 for(size_t i=0;i<p->cue_count;i++)if(cue_matches(&q,p->cues[i].phrase)&&(!found||p->cues[i].priority>priority)){
  found=1;priority=p->cues[i].priority;intent=p->cues[i].intent;
 }
 r->intent=dupstr(intent);if(!r->intent){st=LSS_MLNG_MEMORY;goto fail;}
 for(size_t i=0;i<r->n;i++){
  size_t k=r->tokens[i].entry_index;char tid[40];token_id(tid,sizeof tid,i);
  const lss_mlng_entry *e=k==LSS_MLNG_NONE?NULL:&p->entries[k];
  vmar_lss_token t={tid,e?e->lemma:r->tokens[i].normalized,e?pos_name(e->pos):"unknown",
   e?e->features:"",e?"lexicon":"unknown",p->contract.id,r->tokens[i].span};
  ds=vmar_lss_token_add(r->doc,&t);
  if(ds!=VMAR_LSS_OK){st=ds==VMAR_LSS_MEMORY?LSS_MLNG_MEMORY:LSS_MLNG_CONTRACT;goto fail;}
 }
 for(size_t i=0;i<r->n;i++){
  size_t k=r->tokens[i].entry_index;
  if(k!=LSS_MLNG_NONE&&p->entries[k].pos==LSS_MLNG_VERB&&*p->entries[k].relation){
   st=add_relation(r,p,i);if(st!=LSS_MLNG_OK)goto fail;
  }
 }
 for(size_t i=0;i<q.n;i++){free((void*)q.tokens[i].normalized);free(q.alternatives[i]);}
 free(q.tokens);free(q.alternatives);*out=r;return LSS_MLNG_OK;
fail:
 for(size_t i=0;i<q.n;i++){free((void*)q.tokens[i].normalized);free(q.alternatives[i]);}
 free(q.tokens);free(q.alternatives);lss_mlng_free(r);return st;
}
const vmar_lss_document *lss_mlng_document(const lss_mlng_result *r){return r?r->doc:NULL;}
size_t lss_mlng_token_count(const lss_mlng_result *r){return r?r->n:0;}
const lss_mlng_token *lss_mlng_token_at(const lss_mlng_result *r,size_t i){return r&&i<r->n?&r->tokens[i]:NULL;}
size_t lss_mlng_alternative(const lss_mlng_result *r,size_t i,size_t j){return r&&i<r->n&&j<r->tokens[i].alternatives?r->alternatives[i][j]:LSS_MLNG_NONE;}
size_t lss_mlng_unresolved_count(const lss_mlng_result *r){return r?r->nu:0;}
const lss_mlng_unresolved *lss_mlng_unresolved_at(const lss_mlng_result *r,size_t i){return r&&i<r->nu?&r->unresolved[i]:NULL;}
const char *lss_mlng_intent(const lss_mlng_result *r){return r?r->intent:NULL;}

lss_mlng_metrics lss_mlng_get_metrics(const lss_mlng_result *r){
 lss_mlng_metrics m={0};if(!r)return m;
 m.tokens=r->n;m.relations=vmar_lss_relation_count(r->doc);m.unresolved=r->nu;
 for(size_t i=0;i<r->n;i++){
  if(r->tokens[i].alternatives==0)m.unknown++;
  else if(r->tokens[i].alternatives==1)m.recognized++;
  else m.ambiguous++;
 }
 return m;
}

static const char *concept_id(const lss_mlng_result *r,const char *id){
 if(!id||id[0]!='t')return "";
 char *end=NULL;unsigned long n=strtoul(id+1,&end,10);
 return n&&end&&!*end&&n<=r->n?r->concepts[n-1]:"";
}
size_t lss_mlng_signature_count(const lss_mlng_result *r){
 return r?vmar_lss_relation_count(r->doc):0;
}
lss_mlng_status lss_mlng_signature_at(const lss_mlng_result *r,size_t i,lss_mlng_signature *out){
 if(!r||!out)return LSS_MLNG_ARGUMENT;
 vmar_lss_relation v;
 if(vmar_lss_relation_get(r->doc,i,&v)!=VMAR_LSS_OK)return LSS_MLNG_ARGUMENT;
 const char *a=concept_id(r,v.source_id),*b=concept_id(r,v.target_id);
 *out=(lss_mlng_signature){a,v.type,b,v.polarity,v.modality,v.producer,v.evidence,
                          *a&&*b&&*v.type};
 return LSS_MLNG_OK;
}
static int mapped(const lss_mlng_signature *s){
 return s->resolved&&s->subject&&*s->subject&&s->relation&&*s->relation&&
 s->object&&*s->object&&s->polarity&&*s->polarity&&s->modality&&*s->modality;
}
static int same(const lss_mlng_signature *a,const lss_mlng_signature *b){
 return !strcmp(a->subject,b->subject)&&!strcmp(a->relation,b->relation)&&
 !strcmp(a->object,b->object)&&!strcmp(a->polarity,b->polarity)&&!strcmp(a->modality,b->modality);
}
lss_mlng_status lss_mlng_align(const lss_mlng_signature *a,size_t na,
 const lss_mlng_signature *b,size_t nb,lss_mlng_alignment *out){
 if(!out||(!a&&na)||(!b&&nb))return LSS_MLNG_ARGUMENT;
 unsigned char *used=nb?calloc(nb,1):NULL;if(nb&&!used)return LSS_MLNG_MEMORY;
 lss_mlng_alignment v={0};
 for(size_t i=0;i<na;i++){
  if(!mapped(&a[i])){v.unresolved_left++;continue;}
  size_t j=0;while(j<nb&&(used[j]||!mapped(&b[j])||!same(&a[i],&b[j])))j++;
  if(j<nb){used[j]=1;v.matched++;}else v.left_only++;
 }
 for(size_t j=0;j<nb;j++)if(!used[j]){
  if(mapped(&b[j]))v.right_only++;else v.unresolved_right++;
 }
 free(used);*out=v;return LSS_MLNG_OK;
}
lss_mlng_status lss_mlng_compare(const lss_mlng_result *a,const lss_mlng_result *b,lss_mlng_alignment *out){
 if(!a||!b||!out)return LSS_MLNG_ARGUMENT;
 size_t na=lss_mlng_signature_count(a),nb=lss_mlng_signature_count(b);
 lss_mlng_signature *x=na?calloc(na,sizeof *x):NULL,*y=nb?calloc(nb,sizeof *y):NULL;
 if((na&&!x)||(nb&&!y)){free(x);free(y);return LSS_MLNG_MEMORY;}
 lss_mlng_status st=LSS_MLNG_OK;
 for(size_t i=0;i<na;i++)if((st=lss_mlng_signature_at(a,i,&x[i])))goto done;
 for(size_t i=0;i<nb;i++)if((st=lss_mlng_signature_at(b,i,&y[i])))goto done;
 st=lss_mlng_align(x,na,y,nb,out);
done:free(x);free(y);return st;
}

/* Only explicitly encoded feature values are exposed. Unknown values remain
   unavailable, so contextual resolution can abstain. */
static const char *profile_feature(const char *features,const char *key,
 const char *const *values,size_t count){
 size_t k=strlen(key);
 for(const char *p=features;*p;){
  const char *end=strchr(p,';');size_t n=end?(size_t)(end-p):strlen(p);
  if(n>k+1&&!memcmp(p,key,k)&&p[k]=='='){
   for(size_t i=0;i<count;i++)if(strlen(values[i])==n-k-1&&!memcmp(p+k+1,values[i],n-k-1))return values[i];
  }
  if(!end)break;
  p=end+1;
 }
 return NULL;
}
static void context_profile_features(lss_ctx_features *out,const char *features){
 static const char *const gender[]={"masculine","feminine","neuter"};
 static const char *const number[]={"singular","plural"};
 static const char *const person[]={"1","2","3"};
 static const char *const tense[]={"present","past","future"};
 static const char *const mood[]={"indicative","subjunctive","imperative","conditional"};
 #define FEATURE(slot,key,values) out->value[slot]=profile_feature(features,key,values,sizeof(values)/sizeof(values[0]))
 FEATURE(LSS_CTX_GENDER,"gender",gender);
 FEATURE(LSS_CTX_NUMBER,"number",number);
 FEATURE(LSS_CTX_PERSON,"person",person);
 FEATURE(LSS_CTX_TENSE,"tense",tense);
 FEATURE(LSS_CTX_MOOD,"mood",mood);
 #undef FEATURE
}
lss_mlng_status lss_mlng_context_candidates(const lss_mlng_profile *p,const char *token,
 lss_ctx_candidate *out,char (*ids)[32],size_t capacity,size_t *needed){
 if(!needed)return LSS_MLNG_ARGUMENT;
 *needed=0;if(!p||!token||(!out&&capacity)||(out&&!ids))return LSS_MLNG_ARGUMENT;
 lss_mlng_status status=lss_mlng_validate_profile(p);if(status!=LSS_MLNG_OK)return status;
 char *key=NULL;int st=lss_ctx_key(token,&key);
 if(st)return st==2?LSS_MLNG_MEMORY:LSS_MLNG_UTF8;
 size_t n=0;
 for(size_t i=0;i<p->entry_count;i++){
  char *form=NULL;st=lss_ctx_key(p->entries[i].form,&form);
  if(st){free(key);return st==2?LSS_MLNG_MEMORY:LSS_MLNG_CONTRACT;}
  int same=!strcmp(key,form);free(form);if(same)n++;
 }
 *needed=n;
 if(!out){free(key);return LSS_MLNG_OK;}
 if(capacity<n){free(key);return LSS_MLNG_CONTRACT;}
 size_t j=0;
 for(size_t i=0;i<p->entry_count;i++){
  char *form=NULL;st=lss_ctx_key(p->entries[i].form,&form);
  if(st){free(key);return st==2?LSS_MLNG_MEMORY:LSS_MLNG_CONTRACT;}
  int same=!strcmp(key,form);free(form);if(!same)continue;
  const lss_mlng_entry *e=&p->entries[i];lss_ctx_candidate c={0};
  /* Profile entries can share a lemma. The entry index is retained by order;
     concept may be empty and is never asserted as external evidence. */
  snprintf(ids[j],32,"entry:%zu",i);
  c.id=ids[j];c.lemma=e->lemma;c.method="perfil";c.evidence=e->concept;
  c.features.value[LSS_CTX_CATEGORY]=pos_name(e->pos);
  context_profile_features(&c.features,e->features);out[j++]=c;
 }
 free(key);return LSS_MLNG_OK;
}

#include "vmar_lss_multilingue/multilingue.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
#define E(f,c,p,r,fl) {f,f,"",c,r,p,fl}
int main(void){
 static const lss_mlng_entry entries[]={
  E("a","a",LSS_MLNG_NOUN,"",0),E("b","b",LSS_MLNG_NOUN,"",0),
  E("v","",LSS_MLNG_VERB,"rel",0),E("no","",LSS_MLNG_PARTICLE,"",LSS_MLNG_NEG),
  E("x","x",LSS_MLNG_NOUN,"",0),E("x","x",LSS_MLNG_VERB,"rel",0)
 };
 lss_mlng_profile p={{"test.profile","es","1","lower","words","forms","order","relations","test"},
  entries,sizeof entries/sizeof entries[0],NULL,0,LSS_MLNG_SVO,5,0};
 lss_mlng_result *r=NULL;
 lss_ctx_candidate candidates[2];char ids[2][32];size_t nc=0;
 CHECK(lss_mlng_context_candidates(&p,"x",candidates,ids,2,&nc)==0&&nc==2);
 CHECK(strcmp(candidates[0].id,candidates[1].id));
 lss_ctx_features ctx={{0}};ctx.value[LSS_CTX_CATEGORY]="verb";
 lss_ctx_decision decisions[2];lss_ctx_outcome outcome;size_t selected;
 CHECK(!lss_ctx_resolve(candidates,nc,&ctx,decisions,&outcome,&selected));
 CHECK(outcome==LSS_CTX_RESOLVED&&selected==1);
 CHECK(lss_mlng_validate_profile(&p)==0);
 CHECK(lss_mlng_analyze(&p,"id","A no v b.","",&r)==0);
 vmar_lss_relation rel;CHECK(vmar_lss_relation_count(lss_mlng_document(r))==1);
 CHECK(vmar_lss_relation_get(lss_mlng_document(r),0,&rel)==0&&!strcmp(rel.polarity,"negative"));
 CHECK(vmar_lss_dependency_count(lss_mlng_document(r))==2);
 lss_mlng_free(r);r=NULL;
 CHECK(lss_mlng_analyze(&p,"id","A v x.","",&r)==0);
 CHECK(lss_mlng_token_at(r,2)->alternatives==2&&lss_mlng_unresolved_count(r)==1);
 CHECK(vmar_lss_relation_count(lss_mlng_document(r))==0);lss_mlng_free(r);r=NULL;
 p.order=LSS_MLNG_SOV;
 CHECK(lss_mlng_analyze(&p,"id","a b v","",&r)==0);
 CHECK(vmar_lss_relation_get(lss_mlng_document(r),0,&rel)==0&&!strcmp(rel.source_id,"t1")&&!strcmp(rel.target_id,"t2"));
 lss_mlng_free(r);r=NULL;p.order=LSS_MLNG_VSO;
 CHECK(lss_mlng_analyze(&p,"id","v a b","",&r)==0);
 CHECK(vmar_lss_relation_get(lss_mlng_document(r),0,&rel)==0&&!strcmp(rel.source_id,"t2")&&!strcmp(rel.target_id,"t3"));
 lss_mlng_free(r);r=NULL;
 CHECK(lss_mlng_analyze(&p,"id","\xff","",&r)==LSS_MLNG_UTF8&&r==NULL);
 p.window=0;CHECK(lss_mlng_validate_profile(&p)==LSS_MLNG_ARGUMENT);
 puts("LSS-H10 contratos multilingues PASS");return 0;
}

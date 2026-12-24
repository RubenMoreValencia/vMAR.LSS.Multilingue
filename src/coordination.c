#include "vmar_lss_multilingue/coordination.h"
#include <string.h>
lss_rel_status lss_mlng_assess(const lss_mlng_signature *s,const char *id,
 const char *doc,const double f[LSS_REL_DIM],int scope,int conflict,lss_rel_result *out){
 if(!s||!id||!doc||!f||!out)return LSS_REL_ARGUMENT;
 lss_rel_item x={id,doc,s->evidence.start,s->evidence.end,
                s->resolved&&s->evidence.end>s->evidence.start,scope,conflict,{0}};
 memcpy(x.f,f,sizeof x.f);
 return lss_rel_rule(&x,out);
}

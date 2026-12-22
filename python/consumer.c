#include "vmar_lss_multilingue/multilingue.h"
#include <stdio.h>
static const lss_mlng_entry entries[]={
 {"evidencia","evidencia","","evidence","",LSS_MLNG_NOUN,0},
 {"confirma","confirmar","","","confirm",LSS_MLNG_VERB,0},
 {"mejora","mejora","","improvement","",LSS_MLNG_NOUN,0},
 {"no","no","","","",LSS_MLNG_PARTICLE,LSS_MLNG_NEG}};
static const lss_mlng_profile profile={
 {"demo.es","es","1","lower","words","forms","SVO","relations","example"},
 entries,sizeof(entries)/sizeof(entries[0]),NULL,0,LSS_MLNG_SVO,5,0};
int main(int argc,char **argv){
 if(argc!=3){fprintf(stderr,"usage: multilingue TEXT QUESTION\n");return 2;}
 lss_mlng_result *r=NULL;
 int status=lss_mlng_analyze(&profile,"python",argv[1],argv[2],&r);
 if(status)return 3;
 lss_mlng_metrics m=lss_mlng_get_metrics(r);
 printf("{\"tokens\":%zu,\"recognized\":%zu,\"unknown\":%zu,\"ambiguous\":%zu,\"relations\":%zu,\"unresolved\":%zu}\n",m.tokens,m.recognized,m.unknown,m.ambiguous,m.relations,m.unresolved);
 lss_mlng_free(r);return 0;
}

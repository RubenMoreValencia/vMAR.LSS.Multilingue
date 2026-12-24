#include "vmar_lss_multilingue/multilingue.h"
#define N(f,c) {f,f,"",c,"",LSS_MLNG_NOUN,0}
#define V(f,l,r) {f,l,"", "",r,LSS_MLNG_VERB,0}
#define P(f,fl) {f,f,"","", "",LSS_MLNG_PARTICLE,fl}
static const lss_mlng_entry entries[]={
 N("evidencia","evidence"),N("mejora","improvement"),N("proceso","process"),N("estrategia","strategy"),
 N("memoria","memory"),N("ajuste","adjustment"),N("error","error"),N("aprendizaje","learning"),
 N("control","control"),N("agua","water"),N("riesgo","risk"),
 V("confirma","confirmar","validation"),V("reduce","reducir","reduction"),V("reducir","reducir","reduction"),
 V("activa","activar","activation"),V("muestra","mostrar","evidence"),
 P("no",LSS_MLNG_NEG),P("puede",LSS_MLNG_MODAL),P("y",LSS_MLNG_BOUNDARY),
 P("pero",LSS_MLNG_BOUNDARY),P("la",0),P("el",0),P("qué",0),P("por",0),P("cómo",0)
};
static const lss_mlng_cue cues[]={
 {"qué evidencia","evidence",30},{"que evidencia","evidence",30},{"por qué","causality",20},
 {"cómo","process",20},{"qué","information",10},{"que","information",10}
};
static const lss_mlng_profile profile={
 {"lss.es.pilot.v1","es","1","latin_lower_preserve_v1","latin_words_v1",
 "h03_subset_with_annotations","bounded_svo_v1","curated_alignment_v1","h03.pilot.subset"},
 entries,sizeof entries/sizeof entries[0],cues,sizeof cues/sizeof cues[0],LSS_MLNG_SVO,5,0
};
const lss_mlng_profile *lss_es_profile(void){return &profile;}

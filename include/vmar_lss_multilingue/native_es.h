#ifndef VMAR_LSS_NATIVE_ES_H
#define VMAR_LSS_NATIVE_ES_H
#include "vmar_lss_multilingue/multilingue.h"
#include "vmar_lss_es/resources.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct lss_mlng_es_result lss_mlng_es_result;
typedef struct {
 size_t lexical_tokens,pln_edges,udt_relations,exp_candidates,mapped,unresolved;
} lss_mlng_es_metrics;
/* Native Spanish route. Resources borrowed only during the call. Context uses
   H15 context flags. Output signatures refer to static curated identifiers. */
lss_mlng_status lss_mlng_es_native(const lss_es_bundle *,const char *document_id,
 const char *source,const char *question,unsigned context,lss_mlng_es_result **);
void lss_mlng_es_free(lss_mlng_es_result *);
lss_mlng_es_metrics lss_mlng_es_get_metrics(const lss_mlng_es_result *);
size_t lss_mlng_es_signature_count(const lss_mlng_es_result *);
lss_mlng_status lss_mlng_es_signature_at(const lss_mlng_es_result *,size_t,lss_mlng_signature *);
#ifdef __cplusplus
}
#endif
#endif

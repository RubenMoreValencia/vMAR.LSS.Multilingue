run <- Sys.getenv("LSS_H19_RUN")
stopifnot(nzchar(run),file.exists(file.path(run,"C_PASS.txt")))
exe <- file.path(run,"build-h17","lss_h19_eval")
es <- file.path(run,"vMAR.LSS.ES","resources","es")
pairs <- read.delim(file.path(run,"vMAR.LSS.Multilingue","data","pares_h19.tsv"),
                    stringsAsFactors=FALSE,check.names=FALSE)
stopifnot(file.exists(exe),!anyDuplicated(pairs$id))
evaluate <- function(mode,source,question) {
  err <- tempfile();on.exit(unlink(err))
  lines <- system2(exe,c(mode,shQuote(es),shQuote(source),shQuote(question)),stdout=TRUE,stderr=err)
  if(!is.null(attr(lines,"status")))stop(paste(readLines(err,warn=FALSE),collapse="\n"))
  rows <- strsplit(lines,"\t",fixed=TRUE)
  stopifnot(length(rows)>=1,rows[[1]][1]=="M",length(rows[[1]])==9)
  signatures <- character();unresolved <- 0L
  for(row in rows[-1]) {
    stopifnot(length(row)==9,row[1]=="S",row[7] %in% c("0","1"))
    span <- as.numeric(row[8:9]);stopifnot(all(is.finite(span)),span[1]>=0,
      span[2]>=span[1],span[2]<=nchar(enc2utf8(source),type="bytes"))
    if(row[7]=="1")signatures <- c(signatures,paste(row[2:6],collapse="|"))
    else unresolved <- unresolved+1L
  }
  list(signatures=signatures,unresolved=unresolved,summary=rows[[1]])
}
scores <- list();alignments <- list();details <- list()
for(i in seq_len(nrow(pairs))) {
  p <- pairs[i,]
  gold <- if(p$gold=="-") character() else strsplit(p$gold,";",fixed=TRUE)[[1]]
  outputs <- list(en=evaluate("en",p$en_source,p$en_question),
                  es=evaluate("es",p$es_source,p$es_question),
                  native=evaluate("es-native",p$es_source,p$es_question))
  for(mode in names(outputs)) {
    v <- outputs[[mode]];pred <- v$signatures
    keys <- union(gold,pred)
    tp <- if(length(keys))sum(pmin(tabulate(match(gold,keys),length(keys)),
                                  tabulate(match(pred,keys),length(keys)))) else 0L
    scores[[length(scores)+1L]] <- data.frame(id=p$id,mode=mode,tp=tp,fp=length(pred)-tp,
      fn=length(gold)-tp,unresolved=v$unresolved)
    details[[length(details)+1L]] <- data.frame(id=p$id,mode=mode,
      signatures=if(length(pred))paste(pred,collapse=";") else "-",unresolved=v$unresolved)
  }
  for(mode in c("es","native")) {
    left <- outputs$en$signatures;right <- outputs[[mode]]$signatures
    keys <- union(left,right)
    lc <- if(length(keys))tabulate(match(left,keys),length(keys)) else integer()
    rc <- if(length(keys))tabulate(match(right,keys),length(keys)) else integer()
    matched <- sum(pmin(lc,rc))
    expected <- c(matched,length(left)-matched,length(right)-matched,
                  outputs$en$unresolved,outputs[[mode]]$unresolved)
    cmd <- if(mode=="es") "align" else "align-native"
    err <- tempfile()
    line <- system2(exe,c(cmd,shQuote(es),shQuote(p$en_source),shQuote(p$en_question),
                  shQuote(p$es_source),shQuote(p$es_question)),stdout=TRUE,stderr=err)
    unlink(err)
    parts <- strsplit(line,"\t",fixed=TRUE)[[1]]
    stopifnot(length(parts)==6,parts[1]=="A",identical(as.numeric(parts[-1]),as.numeric(expected)))
  }
  en <- sort(outputs$en$signatures);span <- sort(outputs$es$signatures)
  alignments[[i]] <- data.frame(id=p$id,paired_agreement=identical(en,span)&&length(en)>0,
    en_unresolved=outputs$en$unresolved,es_unresolved=outputs$es$unresolved)
}
s <- do.call(rbind,scores); a <- do.call(rbind,alignments)
stopifnot(all(s$tp[s$id %in% c("p01","p02")]==1),
          all(s$fp[s$id %in% c("p01","p02")]==0),
          all(s$tp[s$id=="p07"]==0))
summ <- do.call(rbind,lapply(split(s,s$mode),function(x){
 tp<-sum(x$tp);fp<-sum(x$fp);fn<-sum(x$fn)
 div<-function(a,b)if(b)a/b else NA_real_
 data.frame(mode=x$mode[1],tp=tp,fp=fp,fn=fn,unresolved=sum(x$unresolved),
            precision=div(tp,tp+fp),recall=div(tp,tp+fn),f1=div(2*tp,2*tp+fp+fn))
}))
write.csv(summ,file.path(run,"H19_METRICAS.csv"),row.names=FALSE)
write.table(do.call(rbind,details),file.path(run,"H19_DETALLE.tsv"),sep="\t",quote=FALSE,row.names=FALSE)
write.csv(a,file.path(run,"H19_ALINEACION.csv"),row.names=FALSE)
print(summ)
cat("H19 acuerdo EN/ES con relaciones presentes",sum(a$paired_agreement),"/",nrow(a),"\n")
writeLines(c("H19_R_PASS",paste("R",getRversion()),R.version$platform),file.path(run,"H19_R_PASS.txt"))
cat("LSS-H19 R PASS\n")

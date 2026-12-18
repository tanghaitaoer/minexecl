#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <stdbool.h>
#define SV_IMPLEMENTATION
#include "../sv/sv.h"
#define char_s sizeof(char)
void usage(FILE* stream){
    fprintf(stream,"Usage :./build/execl <input.csv>\n");
}
char *slurp_file(const char *file_path,size_t *size){
    FILE *f=fopen(file_path, "rb");
    char *buffer=NULL;
    if(f==NULL){
        goto error;
    }
    if(fseek(f,0,SEEK_END)<0){
        goto error;
    }
    long length=ftell(f);
    if(length<0){
        goto error;
    }
    buffer=malloc(sizeof(char)*length);
    if(fseek(f, 0,SEEK_SET)<0){
        goto error;
    }
    fread(buffer,sizeof(char),length,f);
    if(ferror(f)!=0){
        goto error;
    }
    if(size!=NULL){
        *size=length;
    }
    fclose(f);
    return buffer;
    error:
    if (buffer!=NULL) {
    free(buffer);
    }
    if(f!=NULL){
        fclose(f);
    }
    return NULL;
}
int main(int argc,char **argv){
if(argc<2){
    usage(stderr);
    fprintf(stderr,"ERROR:input file is not provided\n");
    exit(1);
}
const char *input_file_path=argv[1];
size_t length=0;
char *content=slurp_file(input_file_path,&length);
if(content==NULL){
    fprintf(stderr,"cannot read this file_path:%s error is %s",input_file_path,strerror(errno));
    exit(-1);
}
String_View input={
    .count=length,
    .data=content
};
while (true) {
    String_View line=sv_chop_by_delim(&input, '\n');
    if(line.data==NULL){
        break;
    }
}
return 0;
}

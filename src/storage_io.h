/* Keep the upstream transaction/backup logic; adapt only filesystem calls. */
static int save_file_valid(int f){return f!=0&&f!=-1;}
#define bda_fs_file_is_valid save_file_valid
#ifndef MOTA_TEST_STORAGE
#define MOTA_TEST_STORAGE
#ifdef MOTA_HOST
#include <stdio.h>
#include <direct.h>
static FILE *host_files[8];
static int io_open(const char *path,const char *mode){
    char p[128]="build/saves/";int i,j=12,k=0;const char *leaf=path;
    while(*path){if(*path=='\\')leaf=path+1;path++;}
    while(leaf[k]&&j<126)p[j++]=leaf[k++];p[j]=0;
    for(i=1;i<8;i++)if(!host_files[i]){host_files[i]=fopen(p,mode);return host_files[i]?i:0;}return 0;
}
static int io_read(int f,void *p,unsigned int n){return (int)fread(p,1,n,host_files[f]);}
static int io_write(int f,const void *p,unsigned int n){return (int)fwrite(p,1,n,host_files[f]);}
static int io_close(int f){int r=fclose(host_files[f]);host_files[f]=0;return r;}
static void io_flush(void){fflush(0);}
static int io_directory(const char *p){(void)p;return 1;}
static int io_mkdir(const char *p){(void)p;return _mkdir("build/saves");}
#else
static int io_open(const char *p,const char *m){return (int)tpDL_FSTable->fopen(p,m);}
static int io_read(int f,void *p,unsigned int n){return tpDL_FSTable->fread(p,1,n,(FS_FILE*)f);}
static int io_write(int f,const void *p,unsigned int n){return tpDL_FSTable->fwrite(p,1,n,(FS_FILE*)f);}
static int io_close(int f){return tpDL_FSTable->fclose((FS_FILE*)f);}
static void io_flush(void){tpDL_FSTable->flush_cache();}
static int io_mkdir(const char *p){return tpDL_FSTable->mkdir(p);}
static int io_directory(const char *p){
    struct ffblk info;int ok;
    if(tpDL_FSTable->findfirst(p,0xff,&info)!=0)return 0;
    ok=(info.ff_attrib&DA_DIR)!=0;tpDL_FSTable->findclose(&info);return ok;
}
#endif
#endif

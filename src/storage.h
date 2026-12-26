/* Firmware paths are GBK bytes. Legacy root files are read-only import sources. */
static const char *data_dirs[]={"\x41\x3a\x5c\xcf\xb5\xcd\xb3","\x41\x3a\x5c\xcf\xb5\xcd\xb3\x5c\xca\xfd\xbe\xdd","\x41\x3a\x5c\xcf\xb5\xcd\xb3\x5c\xca\xfd\xbe\xdd\x5c\xd3\xce\xcf\xb7","\x41\x3a\x5c\xcf\xb5\xcd\xb3\x5c\xca\xfd\xbe\xdd\x5c\xd3\xce\xcf\xb7\x5c\xc4\xa7\xcb\xfe"};
static const char data_root[]="\x41\x3a\x5c\xcf\xb5\xcd\xb3\x5c\xca\xfd\xbe\xdd\x5c\xd3\xce\xcf\xb7\x5c\xc4\xa7\xcb\xfe\x5c";
#ifndef MOTA_TEST_STORAGE
#define io_open bda_fs_fopen_raw
#define io_read bda_fs_read_raw
#define io_write bda_fs_write_raw
#define io_close bda_fs_close_raw
#define io_flush bda_fs_flush_all
#define io_mkdir bda_fs_mkdir
static int io_directory(const char *path){bda_fs_path_info_t info;bda_fs_path_info_init(&info);return bda_fs_path_info(path,&info)!=-1&&bda_fs_path_info_is_dir(&info);}
#endif
#define SAVE_SLOTS 6
static Game save_buffer,save_verify;
static int slot_valid[7],slot_floor[7],slot_hp[7],slot_minutes[7];
static int storage_saving,storage_return,storage_after,confirm_yes;
static int active_slot;
static void slot_path(char *out,int slot,const char *ext){
 int i=0,j=0;while(data_root[i]){out[i]=data_root[i];i++;}
 out[i++]='S';out[i++]='L';out[i++]='O';out[i++]='T';out[i++]=(char)('1'+slot);out[i++]='.';
 while(ext[j])out[i++]=ext[j++];out[i]=0;
}
static int read_save(const char *path,Game *out){
 int f=io_open(path,"rb"),n;if(!bda_fs_file_is_valid(f))return 0;
 n=io_read(f,out,sizeof(*out));io_close(f);return n==(int)sizeof(*out)&&valid_save(out);
}
static int write_save(const char *path,const Game *s){
 int f=io_open(path,"wb"),n,c;if(!bda_fs_file_is_valid(f))return 0;
 n=io_write(f,s,sizeof(*s));io_flush();c=io_close(f);return n==(int)sizeof(*s)&&c==0;
}
static int read_slot(int slot,Game *out){
 char path[80];
 if(slot==SAVE_SLOTS)return read_save("A:\\MOTA24.SAV",out)||read_save("A:\\MOTA24.BAK",out);
 slot_path(path,slot,"SAV");if(read_save(path,out))return 1;
 slot_path(path,slot,"BAK");return read_save(path,out);
}
static void scan_slots(void){int i;for(i=0;i<=SAVE_SLOTS;i++){
 slot_valid[i]=read_slot(i,&save_buffer);
 if(slot_valid[i]){slot_floor[i]=save_buffer.floor;slot_hp[i]=save_buffer.hp;slot_minutes[i]=save_buffer.seconds/60;}
}}
static int save_slot(int slot){
 char path[80],bak[80],tmp[80];int i;
 if(slot<0||slot>=SAVE_SLOTS)return 0;
 for(i=0;i<4;i++)if(!io_directory(data_dirs[i])&&(io_mkdir(data_dirs[i])==-1||!io_directory(data_dirs[i]))){notice="创建存档目录失败";return 0;}
 slot_path(path,slot,"SAV");slot_path(bak,slot,"BAK");slot_path(tmp,slot,"TMP");
 g.checksum=checksum(&g);
 if(!write_save(tmp,&g)||!read_save(tmp,&save_verify)){notice="保存失败，原存档保留";return 0;}
 /* Preserve the last valid main file before replacement. Never overwrite a
    valid backup with a corrupt main file. TMP is not a committed slot. */
 if(read_save(path,&save_buffer)&&(!write_save(bak,&save_buffer)||!read_save(bak,&save_verify))){notice="备份失败，原存档保留";return 0;}
 if(!write_save(path,&g)||!read_save(path,&save_verify)||save_verify.checksum!=g.checksum){notice="保存失败，可读取备份";return 0;}
 active_slot=slot;notice="进度已保存";return 1;
}
static void open_storage(int saving,int after){
 storage_return=mode;storage_saving=saving;storage_after=after;
 scan_slots();selection=active_slot;mode=SLOTS;notice="";repeat_direction=0;
}

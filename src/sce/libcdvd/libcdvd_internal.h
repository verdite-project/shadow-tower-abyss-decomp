#ifndef LIBCDVD_INTERNAL_H
#define LIBCDVD_INTERNAL_H

#include <sifrpc.h>
#include <libcdvd.h>

extern int SCE_CD_debug;
extern int _sceCd_ncmd_semid;
extern int _sceCd_scmd_semid;
extern int _sceCd_c_cb_sem;
extern volatile int _sceCd_ee_read_mode;
extern volatile int sceCdCbfunc_num;
extern int _sceCd_ncmdrdata[];
extern int _sceCd_ncmdsdata[];
extern int _sceCd_rd_intr_data[];
extern int _sceCd_Read_cur_pos[];
extern sceSifRpcClientData _sceCd_cd_ncmd;
extern int _sceCd_scmdrdata[];
extern sceSifRpcClientData _sceCd_cd_scmd;

int _sceCd_ncmd_prechk(int cmd);
int _sceCd_scmd_prechk(int cmd);
void _sceCd_cd_callback(void *data);
void _sceCd_cd_read_intr(void *pkt);
void CB_DelayTh(int id, unsigned short time, void *arg);
int PowerOffCB(void);
void _Cdvd_cbLoop(void *arg);
void cdvd_exit(void);
void cmd_sem_init(void);
#endif

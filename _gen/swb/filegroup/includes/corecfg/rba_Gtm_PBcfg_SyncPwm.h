#ifndef RBA_GTM_PBCFG_SYNCPWM_H
#define RBA_GTM_PBCFG_SYNCPWM_H

typedef enum
{
    RBA_GTM_SYNCPWM_MODE_DSBL_E,
    RBA_GTM_SYNCPWM_MODE_ASYNC_E,
    RBA_GTM_SYNCPWM_MODE_SYNC_E,
    RBA_GTM_SYNCPWM_MODE_SYNCINT_E
} rba_Gtm_SyncPwm_Mode_ten;

// enums for function rba_Gtm_SyncPwm_EnblChNotif()
// do not change order of these enums as their values
// represent bitfield values of the IRQ_EN.IRQ_NOTIFY register
typedef enum
{
    rba_Gtm_SyncPwm_ChNotif_None_e = 0x0,
    rba_Gtm_SyncPwm_ChNotif_Prd_e  = 0x1,
    rba_Gtm_SyncPwm_ChNotif_Pls_e  = 0x2,
    rba_Gtm_SyncPwm_ChNotif_Both_e = 0x3
} rba_Gtm_SyncPwm_ChNotif_ten;

typedef enum
{
    rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl,
    RBA_GTM_NUM_SYNCPWMS_E
} rba_Gtm_SyncPwm_Id_ten;

#define RBA_GTM_SYNCPWM_RBA_IOEXTCJ135_HTRCTRL_CONF
#define RBA_GTM_NUM_SYNCPWMS 1



// OutId used to access output look-up table
typedef enum
{
    rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrCtrl0,
    RBA_GTM_NUM_SYNCPWMOUT_E
} rba_Gtm_SyncPwm_OutId_ten;

#define RBA_GTM_SYNCPWMOUT_RBA_IOEXTCJ135_HTRCTRL0_CONF


// RBA_GTM_PBCFG_SYNCPWM_H
#endif


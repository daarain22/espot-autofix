
#ifndef INJVLVPS_DIA_PRIV_H
#define INJVLVPS_DIA_PRIV_H


/************************************************************************/
/* Includes */
/************************************************************************/
#include "dsm.h"


/************************************************************************/
/* Defines */
/************************************************************************/


#define INJVLVPS_DIA_WAIT				0
#define INJVLVPS_DIA_ALLOWED			1
#define INJVLVPS_DIA_READY				2
#define INJVLVPS_DIA_FAULT_TESTED		3
#define INJVLVPS_DIA_FAULT_HANDLING		4
#define INJVLVPS_DIA_FAULT_HEALING		5
#define INJVLVPS_DIA_FINISHED			7


#define INJVLVPS_DIA_CYLIND				0u
#define INJVLVPS_DIA_BNKIND				1u


/* Return value of method DSM_DebRepCheck
 *
 * bit 0: currently an error but not debounced (DSM_ST_DEB_PRELIM_DEF_MSK)
 * bit 1: debounced error and current status is error (DSM_ST_DEB_DEFECT_MSK)
 * bit 2: debounced error but current status OK (temporarily healed; bit 1 is not set in this case!)
 *        (DSM_ST_DEB_PRELIM_HEAL_MSK)
 * bit 3: test completed in current driving cylce (DSM_ST_DEB_TST_MSK)
 *
 * tested flag is used, to have function always running after startup */
#define INJVLVPS_DEBOUNCED_ERROR 		(DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_TST_MSK)



#define INJVLVPS_CNTFAULTPATH_IC   		4
/* Bitmasken fuer die einzelnen Fehler - Vorteil: mehrere Fehler sind so verknuepfbar */
/* Kombinierte Fehlerinformationen fuer die einzelnen Fehlerpfade (DFCs) */
#define INJVLVPS_DIA_CESPIINIT_BMSK		(1<<FSCINJS_POS_CE_SPIINIT)
#define INJVLVPS_DIA_CESPIREQ_BMSK		(1<<FSCINJS_POS_CE_SPIREQ )
#define INJVLVPS_DIA_CESPITX_BMSK		(1<<FSCINJS_POS_CE_SPITX  )
#define INJVLVPS_DIA_CEVALDIFF_BMSK		(1<<FSCINJS_POS_CE_VALDIFF)




/************************************************************************/
/* Type definition */
/************************************************************************/


/* Datensammlung fuer DSM-Fehlerpfade */
typedef struct
{
    const DSM_DFCType	*faultname_ptr;
	const uint32		 bitmsk_reqfaulttested;
	const uint32		 bitmsk_reqfaultstatus;
	const uint32		 bitmsk_optfaulttested;
	const uint32		 bitmsk_optfaultstatus;
	const uint8		    *abmmask_ptr;
	const uint8			 individuality;
} InjVlvPs_DSMFaultPath_Const_t;


/* Datensammlung fuer rein informative Fehlerzaehler */
typedef struct
{
	 	  uint8			*fault_ctr_pu8;
	const uint32		 bitmsk_faultstatus;
} InjVlvPs_FaultPathIC_Const_t;


typedef struct
{
	const uint32		 inj_diag_ic;
	const uint32		 inj_drven_ic;
} InjVlvPs_ICInfo_Const_t;


typedef struct
{
	bool	err_b;		/* Status, ob Zylinder Fehlerhaft ist */
	uint8	abm_u8;		/* Ausblendmaske, von der aktueller Zylinder betroffen ist */
} InjVlvPs_Dia_Hdev_t;


#if (SY_DHDEVOE == 1)    /* wenn Funktion DHDEVO aktiviert */
typedef struct
{
	const DSM_FIdType	*BankOnlyErr;
	const DSM_FIdType	*BankTested;
}
InjVlvPs_Bnk_FId_Const_t;
#endif


/************************************************************************/
/* Prototypes */
/************************************************************************/

	void  InjVlvPs_Dia_Proc_Ini(void);
	void  InjVlvPs_Dia_Proc_10ms(void);

#endif   /* INJVLVPS_DIA_PRIV_H */


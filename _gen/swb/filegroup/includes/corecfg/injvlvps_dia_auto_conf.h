/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 * Administrative Information (automatically filled in by [N]estor)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *************************************************************************
 * Points to be taken into consideration when/if the module is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef INJVLVPS_DIA_AUTO_CONF_H
#define INJVLVPS_DIA_AUTO_CONF_H

/* Include Headerfiles */
/* =================== */
#include <common.h>


/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef NUMCYLMAX_SY
	#error >>>> 'NUMCYLMAX_SY' not defined!
#endif



/* Zylinderindividuelle Fehler - Elektrische Fehler */
#define INJVLVPS_CNTFAULTPATH_CYL	4



/* Bitmasken fuer die einzelnen Fehler - Vorteil: mehrere Fehler sind so verknuepfbar */
/* Kombinierte erforderliche Fehlerinformationen fuer die einzelnen Fehlerpfade (DFCs) */
#define	InjVlv_DI_ScBnk_BMSK_ERR_REQ		(0x00000000u)
#define	InjVlv_DI_ScCyl_BMSK_ERR_REQ		(0x00000000u)
#define	InjVlv_DI_ScHsLs_BMSK_ERR_REQ		(FSC_ST_FLTSCHSLS)
#define	InjVlv_DI_NoLd_BMSK_ERR_REQ		(FSC_ST_FLTOL)

/* Kombinierte optionale Fehlerinformationen fuer die einzelnen Fehlerpfade (DFCs) */
#define	InjVlv_DI_ScBnk_BMSK_ERR_OPT		(FSC_ST_FLTSCGNDHS | FSC_ST_FLTSCBATHS | FSC_ST_FLTSCGNDBANK | FSC_ST_FLTSCBATBANK)
#define	InjVlv_DI_ScCyl_BMSK_ERR_OPT		(FSC_ST_FLTSCGNDLS | FSC_ST_FLTSCBATLS)
#define	InjVlv_DI_ScHsLs_BMSK_ERR_OPT		(0x00000000u)
#define	InjVlv_DI_NoLd_BMSK_ERR_OPT		(0x00000000u)


/* Kombinierte erforderliche Tested-Flags fuer die einzelnen Fehlerpfade (DFCs) */
#define	InjVlv_DI_ScBnk_BMSK_TST_REQ		(InjVlv_DI_ScBnk_BMSK_ERR_REQ <<0x10)
#define	InjVlv_DI_ScCyl_BMSK_TST_REQ		(InjVlv_DI_ScCyl_BMSK_ERR_REQ <<0x10)
#define	InjVlv_DI_ScHsLs_BMSK_TST_REQ		(InjVlv_DI_ScHsLs_BMSK_ERR_REQ <<0x10)
#define	InjVlv_DI_NoLd_BMSK_TST_REQ		(InjVlv_DI_NoLd_BMSK_ERR_REQ <<0x10)

/* Kombinierte optionale Tested-Flags fuer die einzelnen Fehlerpfade (DFCs) */
#define	InjVlv_DI_ScBnk_BMSK_TST_OPT		(InjVlv_DI_ScBnk_BMSK_ERR_OPT <<0x10)
#define	InjVlv_DI_ScCyl_BMSK_TST_OPT		(InjVlv_DI_ScCyl_BMSK_ERR_OPT <<0x10)
#define	InjVlv_DI_ScHsLs_BMSK_TST_OPT		(InjVlv_DI_ScHsLs_BMSK_ERR_OPT <<0x10)
#define	InjVlv_DI_NoLd_BMSK_TST_OPT		(InjVlv_DI_NoLd_BMSK_ERR_OPT <<0x10)



CONST_FAST(static const InjVlvPs_DSMFaultPath_Const_t InjVlvPs_FaultPath_Cyl[4])=
{
	 {&(DFC_InjVlv_DI_ScBnk), InjVlv_DI_ScBnk_BMSK_TST_REQ, InjVlv_DI_ScBnk_BMSK_ERR_REQ, InjVlv_DI_ScBnk_BMSK_TST_OPT, InjVlv_DI_ScBnk_BMSK_ERR_OPT, &(InjVlvPs_Dia_AbmScBnk_u8[0]), INJVLVPS_DIA_CYLIND}
	,{&(DFC_InjVlv_DI_ScCyl), InjVlv_DI_ScCyl_BMSK_TST_REQ, InjVlv_DI_ScCyl_BMSK_ERR_REQ, InjVlv_DI_ScCyl_BMSK_TST_OPT, InjVlv_DI_ScCyl_BMSK_ERR_OPT, &(InjVlvPs_Dia_AbmScCyl_u8[0]), INJVLVPS_DIA_CYLIND}
	,{&(DFC_InjVlv_DI_ScHsLs), InjVlv_DI_ScHsLs_BMSK_TST_REQ, InjVlv_DI_ScHsLs_BMSK_ERR_REQ, InjVlv_DI_ScHsLs_BMSK_TST_OPT, InjVlv_DI_ScHsLs_BMSK_ERR_OPT, &(InjVlvPs_Dia_AbmScHsLs_u8[0]), INJVLVPS_DIA_CYLIND}
	,{&(DFC_InjVlv_DI_NoLd), InjVlv_DI_NoLd_BMSK_TST_REQ, InjVlv_DI_NoLd_BMSK_ERR_REQ, InjVlv_DI_NoLd_BMSK_TST_OPT, InjVlv_DI_NoLd_BMSK_ERR_OPT, &(InjVlvPs_Dia_AbmNoLd_u8[0]), INJVLVPS_DIA_CYLIND}
};

						
#endif


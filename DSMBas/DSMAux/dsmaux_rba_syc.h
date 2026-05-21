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
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef DSMAUX_RBA_SYC_H_
#define DSMAUX_RBA_SYC_H_


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/***************************************************************************************************
 interface functions translations for Postdrive
***************************************************************************************************/
#define DSM_SYC_NO_REQ          0u
#define DSM_SYC_PSTDRV_BGN      1u
#define DSM_SYC_PSTDRV_END      2u
#define DSM_SYC_PREDRV          3u

/* afterrun handling of DSM */
#define DSM_Postdrive_Bgn()       DSM_Postdrive(DSM_SYC_PSTDRV_BGN)
#define DSM_Postdrive_End()       DSM_Postdrive(DSM_SYC_PSTDRV_END)
#define DSM_Predrive_Bgn()        DSM_Postdrive(DSM_SYC_PREDRV)
#define DSM_Predrive_End()        DSM_Postdrive(DSM_SYC_PREDRV)

/* and alternative names */
#define DSM_PostDrive_Bgn()       DSM_Postdrive(DSM_SYC_PSTDRV_BGN)
#define DSM_PostDrive_End()       DSM_Postdrive(DSM_SYC_PSTDRV_END)
#define DSM_PreDrive_Bgn()        DSM_Postdrive(DSM_SYC_PREDRV)
#define DSM_PreDrive_End()        DSM_Postdrive(DSM_SYC_PREDRV)

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
/* CDG BSW rba_SyC component does not know DGS pragma concept
 * changed parameter signature to uint8_least because uint is not supported by CDG,
 * but CDG Std_Types.h are available to DGS */
uint8_least DSM_Postdrive(uint8_least stMode);

#endif /* DSMAUX_RBA_SYC_H_ */

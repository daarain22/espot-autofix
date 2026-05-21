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

#ifndef _SVSLMP_VD_PUB_H
#define _SVSLMP_VD_PUB_H



/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */
/* Request Register for continuous SVS */
MEMLAY_USE_ENVRAM (extern uint16, SVSLmp_stReqOn);
/* Request Register for blinking   SVS */
MEMLAY_USE_ENVRAM (extern uint16, SVSLmp_stReqBln);

 
/*
 ******************************************************************************
 * Typedefs
 ******************************************************************************
 */
typedef struct 
{
    uint16 stVld;       /* validity information          */
    uint16 stReq;       /* request information           */
} SVSLmp_VD_LampReq;    /* Struct for SVS-Request values */
                                   




/*
 ******************************************************************************
 * Prototypes
 ******************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_VD_UpdtExtSVSReq( const SVSLmp_VD_LampReq * reqContns,
							  const SVSLmp_VD_LampReq * reqBlink );
void SVSLmp_VD_SetReq (uint16 source, uint8 req);
void SVSLmp_VD_SetExtrReq (uint16 source, uint8 req);
uint8 SVSLmp_VD_GetSVS (void);
uint8 SVSLmp_VD_GetSVS_Disp (void);
uint8 SVSLmp_VD_GetSt (void);
uint16 SVSLmp_VD_GetExtOnReq(void);
uint16 SVSLmp_VD_GetExtBlnReq(void);
bool SVSLmp_VD_ExistSVSOnReq(void);
bool SVSLmp_VD_ExistSVSBlnReq(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
/*
 ******************************************************************************
 * Defines
 ******************************************************************************
 */

/*******************************************************************************
 * Defines for bitpositions of lamp request from different ECUs
 * ==============================================================
 *
 * Bit   SAE Short-Name     Description
 *   00       ECM             Engine Control Module
 *   01       ECM2            Engine Control Module 2
 *   02       TCM             Transmission Control Module
 *   03       TCM2            Transmission Control Module 2
 *   04       DMCM            Drive Motor Control Module 1
 *   05       DMC2            Drive Motor Control Module 2
 *   06       BECM            Battery Energy Control Module
 *   07       BSCM            Brake System Control Module
 *   08       HVAC            HVAC Control Module
 *   09       RDCM            Reductant Control Module
 *   10       BSC2            Brake System Control Module 2
 *   ..
 *   15       ECM-DMDMIL      ECM-Misfire Detection
 *******************************************************************************/
 
#define SVSLMP_LMPREQ_ECM_MSK      		(0x0001u)
#define SVSLMP_LMPREQ_ECM2_MSK     		(0x0002u)
#define SVSLMP_LMPREQ_TCM_MSK      		(0x0004u)
#define SVSLMP_LMPREQ_TCM2_MSK     		(0x0008u)
#define SVSLMP_LMPREQ_DMCM_MSK     		(0x0010u)
#define SVSLMP_LMPREQ_DMC2_MSK     		(0x0020u)
#define SVSLMP_LMPREQ_BECM_MSK     		(0x0040u)
#define SVSLMP_LMPREQ_BSCM_MSK     		(0x0080u)
#define SVSLMP_LMPREQ_HVAC_MSK     		(0x0100u)
#define SVSLMP_LMPREQ_RDCM_MSK     		(0x0200u)
#define SVSLMP_LMPREQ_BSC2_MSK    		(0x0400u)
#define SVSLMP_LMPREQ_ECM_DMDMIL_MSK  	(0x8000u)

/* OWN-ECU: ECM + DMDMIL */
#define SVSLMP_OWNECU_MSK  (SVSLMP_LMPREQ_ECM_MSK|SVSLMP_LMPREQ_ECM_DMDMIL_MSK)

/******************************************************************************
 * Defines for bitpositions of lamp request from DSM exterior requesters of ECM 
 * used by SVSLmp_VD_SetExtrReq()
 * =========================================================================
 *
 * Bit     	description
 *   00    	request redirected to glow lamp
 *   01 - 16	reserved. To be defined in DSM_Conf
 *****************************************************************************/
#define SVSLMP_GLW_MSK         			(0x0001u) 

/******************************************************************************
 *  States of the State Machine
 * =============================
 *
 * Hex     description
 *   0x00    Init
 *   0x01    Inactive
 *   0x02    Visibility Test
 *   0x04    Display Error (= Normal Mode)
 *****************************************************************************/
#define SVSLMP_INACT_MSK       (0x01u)
#define SVSLMP_VISTST_MSK      (0x02u)
#define SVSLMP_DISERRST_MSK    (0x04u)




/******************************************************************************
 *  Coding of request variables
 * =============================
 *
 * Hex     description
 *   0x00    No Request
 *   0x01    Continuous SVS Request
 *   0x02    Blinking SVS Request
 *****************************************************************************/
#define SVSLMP_NOREQ_MSK       (0x00u)
#define SVSLMP_SVSON_MSK       (0x01u)
#define SVSLMP_SVSBLN_MSK      (0x02u)


/******************************************************************************
 *  Interface with SVSLmp_DD
 * ==========================
 *
 * Dez     description
 *     0     SVS Off
 * 1-244     Blinking SVS with frequency of 0.1 Hz each unit of values
 *   255     SVS On
*****************************************************************************/
#define SVSLMP_SVSOFF          (0u)
#define SVSLMP_SVSON           (255u)


#endif

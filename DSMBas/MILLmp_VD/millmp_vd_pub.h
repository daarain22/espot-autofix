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

#ifndef _MILLMP_VD_PUB_H
#define _MILLMP_VD_PUB_H





/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */
/* Request Register for continuous MIL */
MEMLAY_USE_ENVRAM (extern uint16, MILLmp_stReqOn);
/* Request Register for blinking   MIL */
MEMLAY_USE_ENVRAM (extern uint16, MILLmp_stReqBln);





/*
 ******************************************************************************
 * Typedefs
 ******************************************************************************
 */
typedef struct
{
    uint16 stVld;       /* validity information          */
    uint16 stReq;       /* request information           */
} MILLmp_VD_LampReq;    /* Struct for Mil-Request values */





/*
 ******************************************************************************
 * Prototypes
 ******************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_VD_UpdtExtMilReq( const MILLmp_VD_LampReq * reqContns,
                              const MILLmp_VD_LampReq * reqBlink );
void MILLmp_VD_SetReq (uint16 source, uint8 req);
uint8 MILLmp_VD_GetMIL (void);
uint8 MILLmp_VD_GetSt (void);
uint16 MILLmp_VD_GetExtOnReq(void);
uint16 MILLmp_VD_GetExtBlnReq(void);
bool MILLmp_VD_ExistMILOnReq(void);
bool MILLmp_VD_ExistMILBlnReq(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END





/*
 ******************************************************************************
 * Defines
 ******************************************************************************
 */

/******************************************************************************
 *  Defines for bit positions of lamp request from different ECUs
 * ===============================================================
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
 *   09       AWDC            All Wheel Drive Control Module
 *   10       BSC2            Brake System Control Module 2
 *   ..
 *   15       ECM-DMDMIL      ECM-Misfire Detection
 ******************************************************************************/
#define MILLMP_LMPREQ_ECM_MSK         (0x0001u)
#define MILLMP_LMPREQ_ECM2_MSK        (0x0002u)
#define MILLMP_LMPREQ_TCM_MSK         (0x0004u)
#define MILLMP_LMPREQ_TCM2_MSK        (0x0008u)
#define MILLMP_LMPREQ_DMCM_MSK        (0x0010u)
#define MILLMP_LMPREQ_DMC2_MSK        (0x0020u)
#define MILLMP_LMPREQ_BECM_MSK        (0x0040u)
#define MILLMP_LMPREQ_BSCM_MSK        (0x0080u)
#define MILLMP_LMPREQ_HVAC_MSK        (0x0100u)
#define MILLMP_LMPREQ_AWDC_MSK        (0x0200u)
#define MILLMP_LMPREQ_BSC2_MSK        (0x0400u)
#define MILLMP_LMPREQ_BEC2_MSK        (0x1000u)
#define MILLMP_LMPREQ_DMC3_MSK        (0x2000u)

#define MILLMP_LMPREQ_ECM_DMDMIL_MSK  (0x8000u)

/* OWN-ECU: ECM + DMDMIL */
#define MILLMP_OWNECU_MSK  (MILLMP_LMPREQ_ECM_MSK|MILLMP_LMPREQ_ECM_DMDMIL_MSK)


/******************************************************************************
 *  States of the State Machine
 * =============================
 *
 * Hex     Description
 *   0x00    Init
 *   0x01    Inactive
 *   0x02    Visibility Test
 *   0x10    Visibility Test Timer      (== 0x12)
 *   0x20    Visibility Test Afterstart (== 0x22)
 *   0x04    Display Error (= Normal Mode)
 *****************************************************************************/
#define MILLMP_INACT_MSK              (0x01u)
#define MILLMP_VISTST_MSK             (0x02u)
#define MILLMP_DISERRST_MSK           (0x04u)
#define MILLMP_VISTIMER_MSK           (0x10u)
#define MILLMP_SYNTIMER_MSK           (0x20u)


/******************************************************************************
 *  Coding of request variables
 * =============================
 *
 * Hex     Description
 *   0x00    No Request
 *   0x01    Continuous MIL Request
 *   0x02    Blinking MIL Request
 *****************************************************************************/
#define MILLMP_NOREQ_MSK              (0x00u)
#define MILLMP_MILON_MSK              (0x01u)
#define MILLMP_MILBLN_MSK             (0x02u)


/******************************************************************************
 *  Interface with MILLmp_DD
 * ==========================
 *
 * Dez     Description
 *     0     MIL Off
 *    10     Blinking MIL with frequency of 1 Hz
 *   255     MIL On
 *****************************************************************************/
#define MILLMP_MILOFF                 (0u)
#define MILLMP_MIL1HZ                 (10u)
#define MILLMP_MILON                  (255u)


#endif

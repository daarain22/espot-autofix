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

#ifndef SVSLMP_DD_PRIV_H_
#define SVSLMP_DD_PRIV_H_

/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */
#if (SVSLMP_PWRSTG_SY > 0)
/* Structure for power stage error handling */
extern DevLib_DigOutStat_t SVSLmp_DigOutStatStruct;
#endif

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
/* remaining time for switch of SVS state during SVS_BLINK */
extern uint8 SVSLmp_tiRmnBln;
extern uint8 SVSLmp_tiRmnBln_Disp;
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END





/*
 ******************************************************************************
 * Defines
 ******************************************************************************
 */

/* Constants for single bits in ErrLmp_stSVS */
#define SVSLMP_DD_SVSON_INTREQ_MSK     (0x01u)
#define SVSLMP_DD_SVSBLN_INTREQ_MSK    (0x02u)
#define SVSLMP_DD_SVSON_EXTREQ_MSK     (0x04u)
#define SVSLMP_DD_SVSBLN_EXTREQ_MSK    (0x08u)
#define SVSLMP_DD_SVSTST_MSK           (0x10u)
#define SVSLMP_DD_SVSON_MSK            (0x40u)
#define SVSLMP_DD_SVSBLN_MSK           (0x80u)





/*
 ******************************************************************************
 * Prototypes
 ******************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 SVSLmp_DD_ErrLmp_Adapt (uint8 stSVS, bool stPs, uint16 stReqOn, uint16 stReqBln);
bool SVSLmp_DD_stSVS2stSWT (uint8 stSVS, bool stPs, uint8 *tiRmnBln);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif /* SVSLMP_DD_PRIV_H_ */

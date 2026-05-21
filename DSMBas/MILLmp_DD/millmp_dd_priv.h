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

#ifndef MILLMP_DD_PRIV_H_
#define MILLMP_DD_PRIV_H_

/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */
#if (MILLMP_PWRSTG_SY > 0)
/* Structure for power stage error handling */
extern DevLib_DigOutStat_t MILLmp_DigOutStatStruct;
#endif

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
/* remaining time for switch of MIL state during MIL_BLINK */
extern uint8 MILLmp_tiRmnBln;
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END





/*
 ******************************************************************************
 * Defines
 ******************************************************************************
 */

/* Constants for single bits in ErrLmp_stMIL */
#define MILLMP_DD_MILON_INTREQ_MSK     (0x01u)
#define MILLMP_DD_MILBLN_INTREQ_MSK    (0x02u)
#define MILLMP_DD_MILON_EXTREQ_MSK     (0x04u)
#define MILLMP_DD_MILBLN_EXTREQ_MSK    (0x08u)
#define MILLMP_DD_MILTST_MSK           (0x10u)
#define MILLMP_DD_MILON_MSK            (0x40u)
#define MILLMP_DD_MILBLN_MSK           (0x80u)





/*
 ******************************************************************************
 * Prototypes
 ******************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 MILLmp_DD_ErrLmp_Adapt (uint8 stMIL, bool stPs, uint16 stReqOn, uint16 stReqBln);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif /* MILLMP_DD_PRIV_H_ */

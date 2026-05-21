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

#ifndef _EMCTL_VALCALC_PUB_H
#define _EMCTL_VALCALC_PUB_H

/*
 ***************************************************************************************************
 * moduledescription
 *
 *
 ***************************************************************************************************
 */
/*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */
#define EMCTL_ST_MLS1  1   /* Engine mount  1 */
#define EMCTL_ST_MLS2  2   /* Engine mount  2 */
#define EMCTL_ST_GTL1  4   /* Gearbox mount 1 */
#define EMCTL_ST_GTL2  8   /* Gearbox mount 2 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/*
 *********************************************************************
 * Prototypes
 *********************************************************************
 */

__PRAGMA_USE__CODE__engda__LowSpeed__START
void EMCtl_ValCalc_Proc_Ini(void);
__PRAGMA_USE__CODE__engda__LowSpeed__END

 #if (POSTDRV_SOFTRST_SY == 0)
__PRAGMA_USE__CODE__engda__LowSpeed__START
void EMCtl_ValCalc_Proc_ReIni(void);
__PRAGMA_USE__CODE__engda__LowSpeed__END
#endif

__PRAGMA_USE__CODE__engda__NormalSpeed__START
void EMCtl_ValCalc_Proc(void);
__PRAGMA_USE__CODE__engda__NormalSpeed__END


#endif  /*_EMCTL_VALCALC_PUB_H */

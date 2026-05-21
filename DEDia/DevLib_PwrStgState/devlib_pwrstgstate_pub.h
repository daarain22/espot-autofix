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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

#ifndef _DEVLIB_PWRSTGSTATE_PUB_H
#define _DEVLIB_PWRSTGSTATE_PUB_H       /* Prevent this header from further inclusions.         */
    /*
     ***********************************************************************************************
     * type defs and enums
     ***********************************************************************************************
     */

    /* Bit positions in the message DevLib_stPwrStgEnaCond */
    #define DEVLIB_PSDISBL_PREDRIVE_BP    0x00
    #define DEVLIB_PSDISBL_POSTDRIVE_BP   0x01
    #define DEVLIB_PSDISBL_LOWBATTU_BP    0x02
    #define DEVLIB_PSDISBL_HIGHBATTU_BP   0x03
    #define DEVLIB_PSDISBL_PERM_BP        0x04
    #define DEVLIB_PSDISBL_BATTCORFAC_BP  0x05
    #define DEVLIB_MOCSOP_PSTSTACTV_BP    0x08     /* Bit indicates that powerstage test by MoCSOP is not completed */

    /*
     ***********************************************************************************************
     * Prototypes
     ***********************************************************************************************
     */

    __PRAGMA_USE__CODE__devlib__LowSpeed__START
    void DevLib_PwrStgState_Proc_Ini(void);
    __PRAGMA_USE__CODE__devlib__LowSpeed__END

    __PRAGMA_USE__CODE__devlib__NormalSpeed__START
    void DevLib_PwrStgState_Proc(void);
    __PRAGMA_USE__CODE__devlib__NormalSpeed__END

#endif

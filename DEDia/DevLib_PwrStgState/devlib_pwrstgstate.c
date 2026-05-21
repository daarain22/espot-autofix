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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"                         /* Common header for the project                      */
#include "devlib_pwrstgstate_priv.h"        /* private header                                     */
#include "devlib_pwrstgstate_inf.h"         /* Own interface/imports header                       */
/**************************************************************************************************/
/*                                                                                                */
/* static variable DECLARATIONS:                                                                  */
/*                                                                                                */
/**************************************************************************************************/

__PRAGMA_USE__devlib__20ms__RAM__x8__START
static bool stBattLoHys;                /* Static variable for hysterisis check for Battery LOW  */
static bool stBattHiHys;                /* Static variable for hysterisis check for Battery HIGH */
static bool stBattCorFacLoHys;          /* Static variable for hysterisis check for Battery
                                            correction factor below one                           */
static bool stBattCorFacHiHys;          /* Static variable for hysterisis check for Battery
                                            correction factor above one                           */
__PRAGMA_USE__devlib__20ms__RAM__x8__END

void DevLib_PwrStgState_Proc_Ini(void)
{
    /* Initialisation of DevLib_stPwrStgEnaCond */
    DevLib_stPwrStgEnaCond = FALSE;

    /* Set bit-4(0-15) to Disable Power Stage and Power Stage Diagnosis Permanently through
       application */
    SrvB_SetBit(DevLib_stPwrStgEnaCond,DEVLIB_PSDISBL_PERM_BP);


#if (DEVLIB_PWRSTGSTATEMOCSOPCHK_SY == 1)
    /* Use MoCSOP_stRdy since MoCSOP_stRdyMsg is not yet initialized.
       In case of soft resets, MoCSOP_stRdy sets to TRUE immediately   */
    SrvB_PutBit(DevLib_stPwrStgEnaCond,  DEVLIB_MOCSOP_PSTSTACTV_BP, (MoCSOP_stRdy == FALSE) );
#endif



    /* Call the variant functionality to initialize bits 6-7 and 13-15 of powerstage  */
    DevLib_PsState_IniVar();

    /* Initialize the static variables for hysterisis checks */
    stBattLoHys =  FALSE;
    stBattHiHys =  FALSE;
    stBattCorFacLoHys = FALSE;
    stBattCorFacHiHys = FALSE;

} /* Initialisation completed */

/**************************************************************************************************/
/* Process Name     : DevLib_PwrStgState_Proc()                                                   */
/* Process description : this process is for calculating                                          */
/*   1.  The state of the engine (After run, Starting)                                            */
/*   2.  The hysterisis check for battery voltage low and battery voltage high                    */
/*   3.  Varian bit updation [Bits 6 and 7]                                                       */
/* Input parameters    : Name                 Description                                         */
/*                       SyC_stSub            System controller sub states                        */
/*                       BattU_u              Battery voltage                                     */
/*                       BattU_facCor         Battery voltage correction factor                   */
/*                       MoCSOP_stRdyMsg      Message indicates whether the power stage test      */
/*                                                  by MoCSOP is completed or not since system start  */
/*                                                                                                */
/* Output value        : Name                 Description                                         */
/*                DevLib_stPwrStgEnaCond      XXX XXXX X XX  X X X X X X                          */
/*                                             |   |   |  |  | | | | | |----- System in pre-drive */
/*                                             |   |   |  |  | | | | |------- System in post-drive  */
/*                                             |   |   |  |  | | | |--------- Battery low voltage   */
/*                                             |   |   |  |  | | |----------- Battery high voltage  */
/*                                             |   |   |  |  | |------------- Permenantly SET.      */
/*                                             |   |   |  |  |--------------- Battery voltage correction factor
                                               |   |   |  |                                     deviated from 1    */
/*                                             |   |   |  |------------------ Bits 6 & 7-Variant impliment. */
/*                                             |   |   |--------------------- Power stage test by MoCSOP while system
                                               |   |                                    start is not yet completed */
/*                                             |   |------------------------- Bits 9-12  Reserved Bits      */
/*                                             |----------------------------- Bits 13-15 Variant impliment  */
/**************************************************************************************************/

void DevLib_PwrStgState_Proc(void)
{

    sint16 uBatttmp1;         /* Temporary variable for eliminating MISRA warning */
    sint16 uBatttmp2;         /* Temporary variable for eliminating MISRA warning */
    uint16 stPwrStg;          /*  temp variable for the powerstage enable state  */
    bool stBattCorFac_HystLo; /* Temporary variable for the hysterisis check of battery correction factor
                                  less than 1 */
    bool stBattCorFac_HystHi; /* Temporary variable for the hysterisis check of battery correction factor
                                  greater than 1 */


    /* Get the value of the message */
    stPwrStg = DevLib_stPwrStgEnaCond;

    uBatttmp1 = BattU_u;     /* BattU_u, BattU_factor are of external type and cannot */
    uBatttmp2 = BattU_facCor;/* be initialised hence copying to local variables and */
                             /* thus eliminating type of */


    /* Set bit-0(0-15) if the system is in pre-drive  */
    SrvB_PutBit(stPwrStg,  DEVLIB_PSDISBL_PREDRIVE_BP   , (SyC_stSub == SYC_PREDRIVE) );

    /* Set bit-1(0-15) if the system is in post drive */
    SrvB_PutBit(stPwrStg,  DEVLIB_PSDISBL_POSTDRIVE_BP, (SyC_stSub == SYC_POSTDRIVE) );

    /* Set bit-2(0-15) depending on the lower battery voltage threshold hysteresis */
    SrvB_PutBit( stPwrStg,
                 DEVLIB_PSDISBL_LOWBATTU_BP,
                 !SrvB_SwitchHystLR_S32_B( uBatttmp1,
                                           Devlib_PwrStg.BattLoHysLo_C,
                                           Devlib_PwrStg.BattLoHysHi_C,
                                           &stBattLoHys
                                         )
               );

    /* Represent the battery voltage low error through DFC */
    /* MISRA RULE 86,43 VIOLATION: The return value from DSM_DebRepCheck is not required */
    DSM_DebRepCheck(DFC_DevLibBattULo,
                    ((SrvB_GetBit(stPwrStg, DEVLIB_PSDISBL_LOWBATTU_BP) != FALSE)
                                              ?DSM_FAULT_PERCENT_100
                                              :DSM_FAULT_PERCENT_00),
                    0,
                    DT);

    /* Set bit-3(0-15) depednding on the higher battery voltage threshold hysteresis */
    SrvB_PutBit( stPwrStg,
                 DEVLIB_PSDISBL_HIGHBATTU_BP,
                 SrvB_SwitchHystLR_S32_B( uBatttmp1,
                                          Devlib_PwrStg.BattHiHysLo_C,
                                          Devlib_PwrStg.BattHiHysHi_C,
                                          &stBattHiHys
                                        )
               );

    /* Represent the battery voltage low error through DFC */
    /* MISRA RULE 86,43 VIOLATION: The return value from DSM_DebRepCheck is not required */
    DSM_DebRepCheck(DFC_DevLibBattUHi,
                    ((SrvB_GetBit(stPwrStg, DEVLIB_PSDISBL_HIGHBATTU_BP) != FALSE)
                                               ?DSM_FAULT_PERCENT_100
                                               :DSM_FAULT_PERCENT_00),
                    0,
                    DT);

    /* Check the hysterisis for battery correction factor less than 1 and store the result in stBattCorFac_HystLo */
    stBattCorFac_HystLo = (!(SrvB_SwitchHystLR_S32_B( uBatttmp2,
                                                      Devlib_PsDisbl.facLowHysLo_C,
                                                      Devlib_PsDisbl.facLowHysHi_C,
                                                      &stBattCorFacLoHys)
                            )
                          );

    /* Check the hysterisis for battery correction factor greater than 1 and store the result in stBattCorFac_HystHi */
    stBattCorFac_HystHi = (SrvB_SwitchHystLR_S32_B( uBatttmp2,
                                                    Devlib_PsDisbl.facHighHysLo_C,
                                                    Devlib_PsDisbl.facHighHysHi_C,
                                                    &stBattCorFacHiHys)
                          );

    /* Check if battery correction factor is deviated from 1 */
    /* To optimize the resources stBattCorFac_HystLo is used to store the result of the OR operation */
    stBattCorFac_HystLo = (stBattCorFac_HystLo || stBattCorFac_HystHi);

    /* Update the battery voltage correction factor state in the message */
    SrvB_PutBit( stPwrStg , DEVLIB_PSDISBL_BATTCORFAC_BP , stBattCorFac_HystLo);

#if (DEVLIB_PWRSTGSTATEMOCSOPCHK_SY == 1)
    /* Set bit-8(0-15) if test of the power stages, done by the MoCSOP while the system starts is not yet completed */
    SrvB_PutBit(stPwrStg , DEVLIB_MOCSOP_PSTSTACTV_BP , (MoCSOP_stRdyMsg == FALSE) );
#else
    /* Set bit-8(0-15) static to 0 MoCSOP check not supported */
    SrvB_PutBit(stPwrStg , DEVLIB_MOCSOP_PSTSTACTV_BP , FALSE );
#endif

    /* Call the variant functionality to update the remaining bits */
    DevLib_PsState_Var( &stPwrStg );

    DevLib_stPwrStgEnaCond = stPwrStg; /*Assign the value to the output message*/

}/* end of process */

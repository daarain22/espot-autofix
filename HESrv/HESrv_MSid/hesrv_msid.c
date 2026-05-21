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

#include "common.h"
#include "hesrv_msid_inf.h"
#include "hesrv_msid_priv.h"

#if ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

typedef enum
{
    HESRV_ST_IDLE,
    HESRV_ST_READ,
    HESRV_ST_READWAIT,
    HESRV_ST_WRITE,
    HESRV_ST_WRITEWAIT
} HESrv_st_t;

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
static HESrv_st_t   HESrv_stEeprom_s;
static uint8        HESrv_dMSValue_u8;
static uint8        HESrv_stOrderEEP_u8;

#endif /*end of ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))*/


#if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )

/**
 ***************************************************************************************************
 * Init Process for ECU Identifier
 *
 * This process acts as sender of HESrv_stMSid. In fact the value will be written before OS runs.
 *
 * \param               void
 * \return              void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void HESrv_MSid_Proc_Ini(void)
{
 #if ( ( ( (CMBTYP_SY == CMBTYP_DS)&&(HESRV_HETYP_SY == HESRV_MASTERSLAVE) ) || (HESRV_MSIDPLAUSCHECK_SC == 1) ) == 0 )
    return;
 #endif

 #if (HESRV_MSIDPLAUSCHECK_SC == 1)

    HESrv_flgMSidInjPhd = 1; /*Injection prohibited as default*/
    HESrv_cntrMSidSwp = 0; /*Init swap counter*/

    if (  ( BattU_stPwrFail == 0 )          /* stop condition power fail detected   */
       && ( HESrv_stMSidCpl == (uint8) ~(uint32)HESrv_stMSidPin_NV)  /* Check RAM values  */
       )
    {
        if (  ( HESrv_stMSidLrn_msg == 1 ) /*MS id learned?*/
           && ( HESrv_stMSidLrnCpl == (uint8) ~(uint32)HESrv_stMSidLrn_msg)/*Check RAM*/
           )
        {
            if(DSM_GetDscPermission(FId_HESrvMSIDPLAUSCHECK) != FALSE)     /* No port/plausibility failure*/
            {
                if(HESrv_stMSidPin_NV == HESrv_stMSid)  /* Port and RAM identical */
                {   /* -> Detection ok  */
                    HESrv_flgMSidInjPhd = 0; /*Injection enabled*/
                }
                else
                {
                        HESrv_stMSid = HESrv_stMSidPin_NV;
                }
            }
            else
            {
                /*Portfailure, copy MSid from RAM*/
                HESrv_stMSid = HESrv_stMSidPin_NV;
            }
        }
        else
        {
            if (HESrv_flgMSidSwp > 0)
            {
                HESrv_stMSid = HESrv_stMSidPin_NV; /*MS id swapped, read new MS id from RAM*/
            }
        }
    }
    else
    {
        HESrv_stMSidLrn_msg = 0;
        HESrv_flgMSidSwp = 0;
    }

    HESrv_stMSidLrnCpl = (uint8) ~(uint32)HESrv_stMSidLrn_msg;

    #if ( (HESRV_MSIDADP_SC == 1) && (CMBTYP_SY == CMBTYP_GS) )
      /******************/
      /*****Adapter*****/
      /******************/
      B_evasga_msg   = HESrv_flgMSidInjPhd;     /*Injection prohibited*/
      if ( (HESrv_stMSid == 0) || (HESrv_stMSid == 255) )
      {
          /*MS variables*/
          B_masterhw_msg     = 1;
          B_master_msg       = 1;
          sgid_msg           = 0;
          msgsgid_msg        = MSGSGID_M;
          vkSGA_msg          = 0;
          ElecDev_bMstHw = 1;
      }
      else
      {
          /*MS variables*/
          B_masterhw_msg     = 0;
          B_master_msg      = 0;
          sgid_msg           = 1;
          msgsgid_msg        = MSGSGID_S1;
          vkSGA_msg          = 0x1u;
          ElecDev_bMstHw = 0;
      }
    #endif /*   #end (HESRV_MSIDADP_SC == 1 && (CMBTYP_SY == CMBTYP_GS))*/

 #endif /*end (HESRV_MSIDPLAUSCHECK_SC == 1)*/

 #if (CMBTYP_SY == CMBTYP_DS)
    #if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    if (
         ( (HESrv_stMSid == CPU_MASTER_ECU)
         ||(HESrv_stMSid == CPU_SINGLE_ECU) )
       &&( SrvB_GetBit(HESrv_swtMSidConf_C, HESRV_MSID_PIN_RECONFIG_OFF) == 0 )
       )
    {

        /*****************************************************/
        /* attention: special configuration for Master/Slave */
        /* Port4 Pin8 is shared between                      */
        /*           pwm_out_conf.xml (A_T_AGRKWP) and       */
        /*           gpta_conf.xml    (A_P_KWDG).            */
        /* Final decision is then made during startup        */
        /*           Master: Engine Speed out                */
        /*      Slave:  PWM EGR cooling actuator             */
        /* see file: hesrv_msid.c   HESrv_MSid_Proc_Ini()    */
        /*****************************************************/

        /* re-configuration of P4.8 IOCR8-Mux-Cell from LTCA2 0x0B to GPTA0 0x09 on Master */

        Reg_SetBitField(P4, IOCR8, IOCR8_PC8, 0x09);

    }
    #endif
 #endif

}

/**
 ***************************************************************************************************
 * Master/Slave identification.
 *
 * This function reads the pin configuration of the ECU and writes the information to the protected
 * RAM. The Message HESrv_stMSid is initialised with the pin configured value.
 *
 * \param               void
 * \return              void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void HESrv_MSid_OS(void)
{
#if (HESRV_MSTSLAVECAL_SC == 0)
    /*CPU type --> MSid*/
    HESrv_stMSid = Cpu_GetECUType();
#else
	HESrv_stMSid = HESrv_stMSid_C;
#endif

 #if (HESRV_MSIDPLAUSCHECK_SC == 0)
    /*Asiging it to protected RAM (required in case of recovery) */
    HESrv_stMSidPin_NV = HESrv_stMSid;

    /*Writing the compliment to ensure consistence between level 1 and level 2*/
    /*Compliment value is checked against the original value in function monitoring (MoFFrm_Co)*/
    HESrv_stMSidCpl = (uint8) ~(uint32)HESrv_stMSidPin_NV;
 #endif /*end (HESRV_MSIDPLAUSCHECK_SC == 1)*/
}

/**
 ***************************************************************************************************
 * Master/Slave identification process.
 *
 * This function determines M/S setting plausibility, and writes information to the necessary
 * variables.
 *
 * \param               void
 * \return              void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#if (HESRV_MSIDPLAUSCHECK_SC == 1)
void HESrv_MSid_Proc_10ms(void)
{
    uint8 cntrPlausSucMst = 0; /*Successful plausibility check counter for Master*/
    uint8 cntrPlausSucSlave = 0; /*Successful plausibility check counter for Slave*/
    uint8 cntrPlausChk = 0; /*Plausibility check counter*/
    uint8 flgPlausOk = 0;   /*MSid plausible*/
    sint16 RawTmp = 0;     /*Temporary variable for Raw signals.*/

    #if ( ((BRK_BRKR_SY & BRKR_PWM_ON) != 0) && ((BRK_BRKR_SY & BRKR_ADC_ON) == 0) )
    Pwmin_Result_t Brk_PwmResultHyBdPwm   = {0,0,0,0};
    Pwmin_Result_t *Brk_PwmResultHyBdPwmPar = &Brk_PwmResultHyBdPwm;
    #endif /*end ( (BRK_BRKR_SY & BRKR_PWM_ON > 0) && (BRK_BRKR_SY & BRKR_ADC_ON == 0) )*/

    if (Cpu_GetECUType() == HESrv_stMSidPin_NV)
    {
        /*RAM value and PIn value same, delete DFC*/
        /*Delete DFC*/
        (void) DSM_DebRepCheck( DFC_HESrvMSidSwp,
                         DSM_DEBOUNCE_PERCENT_00,
                         0,
                         (uint32)DT);
        HESrv_flgMSidSwp = 0;
    }
    else
    {
        /*MISRA*/
    }

    if ( (HESrv_flgMSidSwp == 1) && (HESrv_stMSid == HESrv_stMSidPin_NV) )
    {
        HESrv_flgMSidSwp = 0;
    }
    else
    {
        /*MISRA*/
    }

    if ( (HESrv_flgMSidInjPhd == 1) && (HESrv_flgMSidSwp == 0) ) /*Injection prohibited and Swap not detected*/
    {
        /*********************/
        /*Plausibility check.*/
        /*********************/
/*Brake redundant status signal check*/
        #if (BRK_BRKR_SY > 0) /*BRK exists*/
        if (SrvB_GetBit(HESrv_swtMSidConf_C, HESRV_MSID_PLAUS_BRKR) == 1)
        {

            /*Reading Raw value*/
            #if ((BRK_BRKR_SY & BRKR_ADC_ON) != 0)  /*ADC is used for brake*/
            RawTmp = Adc_Get(BrkMn_I_A);
            RawTmp = SrvB_Div16(SrvB_Mul32(RawTmp, PRC_RES_REV * 100), BattU_uRaw); /*Ratio calculation of uRaw-Battery voltage*/
            #else /*else (BRK_BRKR_SY & BRKR_ADC_ON != 0)*/
             #if ((BRK_BRKR_SY & BRKR_PWM_ON) != 0) /*PWM is used for brake*/
             /* Reading the raw value from HW pin */
            Pwm_In(BrkHyBd_I_P, Brk_PwmResultHyBdPwmPar);
            RawTmp = SrvB_MulDiv16(Brk_PwmResultHyBdPwm.Pwmin_rDutyCycle, PRC_RES_REV, DTY_CYC_RES_REV);
             #else /*else (BRK_BRKR_SY & BRKR_PWM_ON > 0)*/
               #error >>>> BRK_BRKR_SY definition failure!
             #endif /*end (BRK_BRKR_SY & BRKR_PWM_ON > 0)*/
            #endif /*end (BRK_BRKR_SY & BRKR_ADC_ON > 0)*/

            /*MP*/
            HESrv_rBrkr_MP = RawTmp;

            if (( RawTmp >= HESrv_rMSidPlausBrkrHi_C ) || ( RawTmp < HESrv_rMSidPlausBrkrLo_C ))
            {
                /*Increment successful check counter for master*/
                cntrPlausSucMst = SrvB_Add8(cntrPlausSucMst, 1);
            }
            else
            {
                /*Increment successful check counter for slave*/
                cntrPlausSucSlave = SrvB_Add8(cntrPlausSucSlave, 1);
            }

            /*Increment checked counter*/
            cntrPlausChk = SrvB_Add8(cntrPlausChk, 1);
        }
        #endif /*end (BRK_BRKR_SY > 0)*/

/*APP1 (Pedal sensor 1) check*/
        if (SrvB_GetBit(HESrv_swtMSidConf_C, HESRV_MSID_PLAUS_APP1) == 1)
        {
            /*Sensor value read*/
            RawTmp = Adc_Get(APP1_I_A);

            /*MP*/
            HESrv_uAPP1_MP = RawTmp;

            /*Check for master*/
            if ( ( (MSAPP1_SY == 0) /*APP1 is configured to MASTER*/
                 &&(RawTmp >= HESrv_uMSidPlausAPP1Hi_C)/*Sensor voltage should be above threshold*/
                 )
               ||( (MSAPP1_SY > 0) /*APP1 is configured to SALVE*/
                 &&(RawTmp < HESrv_uMSidPlausAPP1Lo_C)/*Low sensor voltage for MASTER then*/
                 )
               )
            {
                /*Increment successful check counter*/
                cntrPlausSucMst = SrvB_Add8(cntrPlausSucMst, 1);
            }
            else
            {
                /*Check for slave*/
                if ( ( (MSAPP1_SY == 0) /*APP1 is configured to MASTER*/
                     &&(RawTmp < HESrv_uMSidPlausAPP1Lo_C)/*Sensor voltage should be above threshold*/
                     )
                   ||( (MSAPP1_SY > 0) /*APP1 is configured to SALVE*/
                     &&(RawTmp >= HESrv_uMSidPlausAPP1Hi_C)/*Low sensor voltage for MASTER then*/
                     )
                   )
                {
                    /*Increment successful check counter*/
                    cntrPlausSucSlave = SrvB_Add8(cntrPlausSucSlave, 1);
                }

            }
            /*Increment checked counter*/
            cntrPlausChk = SrvB_Add8(cntrPlausChk, 1);
        }

/*APP2 (Pedal sensor 2) check*/
        if (SrvB_GetBit(HESrv_swtMSidConf_C, HESRV_MSID_PLAUS_APP2) == 1)
        {
            /*Sensor value read*/
            RawTmp = Adc_Get(APP2_I_A);

            /*MP*/
            HESrv_uAPP2_MP = RawTmp;

            /*Check for master*/
            if ( ( (MSAPP2_SY == 0) /*APP2 is configured to MASTER*/
                 &&(RawTmp >= HESrv_uMSidPlausAPP2Hi_C)/*Sensor voltage should be above threshold*/
                 )
               ||( (MSAPP2_SY > 0) /*APP2 is configured to SALVE*/
                 &&(RawTmp < HESrv_uMSidPlausAPP2Lo_C)/*Low sensor voltage for MASTER then*/
                 )
               )
            {
                /*Increment successful check counter master*/
                cntrPlausSucMst = SrvB_Add8(cntrPlausSucMst, 1);
            }
            else
            {   /*Check for slave*/
                if ( ( (MSAPP2_SY == 0) /*APP2 is configured to MASTER*/
                     &&(RawTmp < HESrv_uMSidPlausAPP2Lo_C)/*Sensor voltage should be above threshold*/
                     )
                   ||( (MSAPP2_SY > 0) /*APP2 is configured to SALVE*/
                     &&(RawTmp >= HESrv_uMSidPlausAPP2Hi_C)/*Low sensor voltage for MASTER then*/
                     )
                   )
                {
                    /*Increment successful check counter slave*/
                    cntrPlausSucSlave = SrvB_Add8(cntrPlausSucSlave, 1);
                }
            }

            /*Increment checked counter*/
            cntrPlausChk = SrvB_Add8(cntrPlausChk, 1);
        }

/*Brake Light Switch /BRK/ signal check*/
        if (SrvB_GetBit(HESrv_swtMSidConf_C, HESRV_MSID_PLAUS_BRK) == 1)
        {
        #if (BRKSWTECU_SY == 1) /*BRK is used with M/S config?*/

            /*Reading Raw value*/
            RawTmp = Adc_Get(BrkMn_I_A);
            RawTmp = SrvB_Div16(SrvB_Mul32(RawTmp, PRC_RES_REV * 100), BattU_uRaw); /*Ratio calculation of uRaw-Battery voltage*/

            /*MP*/
            HESrv_rBrk_MP = RawTmp;

            if (  ( !(  ( RawTmp < HESrv_rMSidPlausBrkHi_C )
                     &&( RawTmp >= HESrv_rMSidPlausBrkLo_C )
                    )
                  &&( MSBRKADC_SY == 0 )
                  )
                ||( (  ( RawTmp < HESrv_rMSidPlausBrkHi_C )
                     &&( RawTmp >= HESrv_rMSidPlausBrkLo_C )
                    )
                  &&( !(MSBRKADC_SY == 0) )
                  )
               )
            {
                /*Increment successful check counter for master*/
                cntrPlausSucMst = SrvB_Add8(cntrPlausSucMst, 1);
            }
            else
            {
                /*Increment successful check counter for slave*/
                cntrPlausSucSlave = SrvB_Add8(cntrPlausSucSlave, 1);
            }

            /*Increment checked counter*/
            cntrPlausChk = SrvB_Add8(cntrPlausChk, 1);
        #endif /*(BRKSWTECU_SY == 1)*/
        }


        /*Check if successful checks reach the neccessary amount to declare M/S identification plausible*/
        if (        /*MASTER - Success counter for MASTER*/
             (  ( HESrv_stMSid == CPU_MASTER_ECU )
             && ( cntrPlausSucMst >= SrvB_Min_U8(HESrv_nrMSidPlausSuc_C, cntrPlausChk) )
             )
           ||       /*SLAVE - Success counter for MASTER*/
             (  ( HESrv_stMSid == CPU_SLAVE_ECU )
             && ( cntrPlausSucSlave >= SrvB_Min_U8(HESrv_nrMSidPlausSuc_C, cntrPlausChk) )
             )
           )
        {
            flgPlausOk = 1;
        }
        else
        {
            /*M/S plausibilisation result differs from stMSid initialization value (M/S setting is possibly switched)*/
            if ( (HESrv_nrMSidSwpLrn_C < 255) /*Neutral calibration not set*/
               &&( ( ( HESrv_stMSid == CPU_MASTER_ECU )                /*ECU is set as master...*/
                   &&( cntrPlausSucSlave >= SrvB_Min_U8(HESrv_nrMSidPlausSucSwp_C, cntrPlausChk) )/*...but slave is plausibilised*/
                   )
                 ||
                   ( ( HESrv_stMSid == CPU_SLAVE_ECU )                /*ECU is set as slave...*/
                   &&( cntrPlausSucMst >= SrvB_Min_U8(HESrv_nrMSidPlausSucSwp_C, cntrPlausChk) )/*...but plausibilised as master*/
                   )
                 )
               )
            {
                if ( HESrv_cntrMSidSwp >= HESrv_nrMSidSwpLrn_C )
                {
                    /*Swap learned*/
                    HESrv_stMSidPin_NV = (uint8)(!HESrv_stMSid); /*Invert RAM value*/
                    /*Writing the compliment to ensure consistence between level 1 and level 2*/
                    /*Compliment value is checked against the original value in function monitoring (MoFFrm_Co)*/
                    HESrv_stMSidCpl = (uint8) ~(uint32)HESrv_stMSidPin_NV;
                    /*Check if DFC is already set. If yes, then this means that before it was a wrong detection of swap -->
                    on next init the DFC should be deleted.*/
                    if (DSM_GetSFCErr(DSM_GetCheckStatus(DFC_HESrvMSidSwp)) == DSM_DEBOUNCE_PERCENT_00)
                    {
                        /*Set DFC*/
                        (void) DSM_DebRepCheck( DFC_HESrvMSidSwp,
                                         DSM_DEBOUNCE_PERCENT_100,
                                         0,
                                         (uint32)DT);
                    }
                    /*Swap detected*/
                    HESrv_flgMSidSwp = 1;
                }
                else
                {
                    /*Swap threshold not reached, incrementing counter*/
                    HESrv_cntrMSidSwp++;
                }
            }
            else
            {
                /*M/S setting swap is neutrally calibrated, functionality is turned off*/
                /*Or: plausibility not proven for swapped ECU state*/;
            }
        }

        /*Plausibility check END*/

        /*Check if MS id is learned*/
        if( ( flgPlausOk == 1 )
          #if (CMBTYP_SY == CMBTYP_GS)
          &&( GET_B_sgcanp_msg ) /*CAN ok*/
          #else
          /*DS part is not yet made...*/
          #endif /*end of (CMBTYP_SY == CMBTYP_GS)*/
          )
        {   /*Successful learning*/
            HESrv_stMSidPin_NV = HESrv_stMSid; /*Store MSid to RAM*/
            /*Writing the compliment to ensure consistence between level 1 and level 2*/
            /*Compliment value is checked against the original value in function monitoring (MoFFrm_Co)*/
            HESrv_stMSidCpl = (uint8) ~(uint32)HESrv_stMSidPin_NV;
            HESrv_stMSidLrn_msg = 1; /*Set learned bit*/
            HESrv_flgMSidInjPhd = 0;  /*Injection enabled*/
        }
        else
        {
            /*Learning failed*/
            HESrv_stMSidLrn_msg = 0;
        }
        HESrv_stMSidLrnCpl = (uint8) ~(uint32)HESrv_stMSidLrn_msg;
    }

    /*MP*/
    HESrv_cntrPlausSucMst_MP = cntrPlausSucMst;
    HESrv_cntrPlausSucSlave_MP = cntrPlausSucSlave;
    HESrv_flgPlausOk_MP = flgPlausOk;

    /******************/
    /***DFC handling***/
    /******************/
/*Plausibility DFC check*/

    (void) DSM_DebRepCheck( DFC_HESrvMSidPlaus,
                     ( ((HESrv_stMSidLrn_msg == 1) && (Cpu_GetECUType() == HESrv_stMSid)) ?
                       DSM_DEBOUNCE_PERCENT_00 : DSM_DEBOUNCE_PERCENT_100),
                     0,
                     (uint32)DT);

  #if (HESRV_MSIDOPENLOAD_SC == 1)

    #error >>>> This version is not ready for OpenLoad detection of HW Pin!

    RawTmp = SrvB_Div(SrvB_Mul32(Adc_Get(___PINPOSITION___), PRC_RES_REV * 100), BattU_uRaw);
    HESrv_flgMSidPinOpenLoad_msg = (( (RawTmp > HESrv_rMSidOpenLoadHi_C) || (RawTmp < HESrv_rMSidOpenLoadLo_C) ) ? 0 : 1);

    /*M/S open load DFC*/
    (void) DSM_DebRepCheck( DFC_HESrvMSidOpenLoad,
                     ( (HESrv_flgMSidPinOpenLoad_msg) ?
                       DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00),
                     0,
                     (uint32)DT);

    #if ( (HESRV_MSIDADP_SC == 1) && (CMBTYP_SY == CMBTYP_GS) )
    B_esmaster = HESrv_flgMSidPinOpenLoad_msg;
    #endif /*   #end (HESRV_MSIDADP_SC == 1 && (CMBTYP_SY == CMBTYP_GS))*/
  #endif /*end (HESRV_MSIDOPENLOAD_SC == 1)*/


  #if ( (HESRV_MSIDADP_SC == 1) && (CMBTYP_SY == CMBTYP_GS) )
    /******************/
    /*****Adatpter*****/
    /******************/
    B_evasga_msg   = HESrv_flgMSidInjPhd;     /*Injection prohibited*/

    if ( (HESrv_stMSid == 0) || (HESrv_stMSid == 255) )
    {
        /*MS variables*/
        B_masterhw_msg     = 1;
        B_master_msg       = 1;
        sgid_msg           = 0;
        msgsgid_msg        = MSGSGID_M;
        vkSGA_msg          = 0;
        ElecDev_bMstHw = 1;
    }
    else
    {
        /*MS variables*/
        B_masterhw_msg     = 0;
        if (!GET_B_esgcan_msg)
        {
            B_master_msg   = 0;
        }
        else
        {
            B_master_msg   = 1; /*Autark mode*/
        }
        sgid_msg           = 1;
        msgsgid_msg        = MSGSGID_S1;
        vkSGA_msg          = 0x1u;
        ElecDev_bMstHw = 0;
    }
  #endif /*   #end (HESRV_MSIDADP_SC == 1 && (CMBTYP_SY == CMBTYP_GS))*/
}
#endif /*end (HESRV_MSIDPLAUSCHECK_SC == 1)*/

/**
 ***************************************************************************************************
 * Get number of ECU.
 *
 * first ECU (e.g. Single or Master) :  0
 * second ECU (e.g. Slave) : 1
 *
 * \param               void
 * \return              numECU
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint8 HESrv_GetNumECU(void)
{
    return HESrv_stMSidPin_NV;
}
/* Legacy Interface from EcuM configuration Code for Master/Slave Recognition */
 #if (HESRV_DEFNGETECUTYPE_SC == 1)
 uint8 Cpu_GetECUType(void)
 {
	return (EcuM_Rb_GetEcuType());
 }
 #endif /*end of HESRV_DEFNGETECUTYPE_SC == 1*/


#if ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))

/**
 ***************************************************************************************************
 *
 * Description : Update MS value used for connunication config in eeprom for the CB
 *
 * \param       :none
 * \return      :none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void HESrv_UpdEepVal_Proc_1000ms(void)
{
    uint8 stRetEEP_s;

    switch(HESrv_stEeprom_s)
    {
        /* Idle */
        case HESRV_ST_IDLE:
        {
            /* Update of eeprom values is finished */
            break;
        }

        case HESRV_ST_READ:
        {
            /* Read the secretvalue from the eeprom */

            stRetEEP_s = Eep_Read(EEP_CBDATA2_CODMS_U8,
                                  &HESrv_dMSValue_u8,
                                  &HESrv_stOrderEEP_u8
                                 );

            if(stRetEEP_s == EEP_READ_I_ACCEPTED)
            {
                /* Change state to eeprom read access is accepted and running */

                /* Eeprom read access accepted */
                HESrv_stEeprom_s = HESRV_ST_READWAIT;

            }
            else if(stRetEEP_s == EEP_READ_W_FIFO_FULL)
            {
                /* Eeprom routine is actual busy try again */
                /* keep actual state                       */
                break;
            }
            else
            {
                /* Error while placing the eeprom read order */
                HESrv_stEeprom_s = HESRV_ST_WRITE;
                break;
            }
        }


        /* MISRA RULE 61 VIOLATION: fallthrough case is required here */
        case HESRV_ST_READWAIT:
        {
            /* Check eeprom read status */
            if(HESrv_stOrderEEP_u8 == EEP_ORDSTAT_I_SUCCEEDED)
            {
                /* Eeprom read is finished */

                if(HESrv_dMSValue_u8 != HESrv_stMSid_C)
                {
                    /* EEP value is unequal - switch to write state */
                    HESrv_stEeprom_s = HESRV_ST_WRITE;
                }
                else
                {
                    HESrv_stEeprom_s = HESRV_ST_IDLE;
                    break;
                }
            }
            else if(HESrv_stOrderEEP_u8 == EEP_ORDSTAT_I_PENDING)
            {
                /* Eeprom routine is actual running try again later */
                /* keep actual state                                */
                break;
            }
            else
            {
                /* Error while reading from the eeprom */
                HESrv_stEeprom_s = HESRV_ST_WRITE;
            }
        }


        /* MISRA RULE 61 VIOLATION: fallthrough case is required here */
        case HESRV_ST_WRITE:
        {
            HESrv_dMSValue_u8 = HESrv_stMSid_C;

            stRetEEP_s = Eep_Write(EEP_CBDATA2_CODMS_U8,
                                   &HESrv_dMSValue_u8,
                                   &HESrv_stOrderEEP_u8
                                  );

            if(stRetEEP_s == EEP_WRITE_I_ACCEPTED)
            {
                /* Change state to eeprom read access is accepted and running */

                /* Eeprom write access accepted */
                HESrv_stEeprom_s = HESRV_ST_WRITEWAIT;
            }
            else if(stRetEEP_s == EEP_WRITE_W_FIFO_FULL)
            {
                /* Eeprom routine is actual busy try again */
                /* keep actual state                       */
                break;
            }
            else
            {
                /* Error while placing the eeprom write order */
                HESrv_stEeprom_s = HESRV_ST_IDLE;
                break;
            }

        }

        /* Misra warning : fall trough intended */

        /* Wait for the read result */
        case HESRV_ST_WRITEWAIT:
        {
            if(HESrv_stOrderEEP_u8 == EEP_ORDSTAT_I_SUCCEEDED)
            {
                /* Eeprom write is finished */
                HESrv_stEeprom_s = HESRV_ST_IDLE;
                break;
            }
            else if(HESrv_stOrderEEP_u8 == EEP_ORDSTAT_I_PENDING)
            {
                /* Eeprom routine is actual running try again later */
                /* keep actual state                                */
                break;
            }
            else
            {
                /* Error while writing the eeprom */
                HESrv_stEeprom_s = HESRV_ST_IDLE;
                break;
            }
        }

        default:
        {
            HESrv_stEeprom_s = HESRV_ST_READ;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * HESrv_UpdEepVal_Proc_ini
 *
 * \param       :none
 * \return      :none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void HESrv_UpdEepVal_Proc_ini(void)
{
    /* Set update status to read first value */
    HESrv_stEeprom_s = HESRV_ST_READ;
}

#endif /*end of ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))*/

#endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/

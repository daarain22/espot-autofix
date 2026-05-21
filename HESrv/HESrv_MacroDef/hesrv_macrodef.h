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
 * $History
 * 
 ************************************************************************* 
 </RBHead>*/

#ifndef _HESRV_MACRODEF_H
#define _HESRV_MACRODEF_H


/**
 ***************************************************************************************************
 * \moduledescription
 * This module provides macros needed for twin-flow projects.
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "hesrv_macrodef_dat.h"

/* _HESRV_MACRODEF_H                                                                              */
#endif /*End of #ifndef _HESRV_MACRODEF_H*/

/*
 ***************************************************************************************************
 * undefines of the macros
 ***************************************************************************************************
 */

/*Function is only needed if control unit is not VCU or HCU*/
#if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )

/***** Following section of undefines are from earlier version of HESrv *****/

/*MISRA RULE 19.15 VIOLATION: inclusion protection here is turned off, while the macros are 
                              re-defined depending on which bank is used.*/
#undef BXX
#undef BXX1PAR
#undef BXX1EXT
#undef POPSWT
#undef B1_AND_SINGLE_CODE
#undef B2_AND_SINGLE_CODE
#undef HESRV_BNK
#undef BANKPOINTER

/***** End of undefines from HESrv *****/

/***** Following section of undefines are from earlier version of DevLib *****/

/* Most important and basic macros for the ActrLib */
#undef NBXX
#undef PRFXX
#undef PREBXX
#undef PREBXX1PAR
#undef SBXX
#undef SUFXX

/* First level macros */
#undef HESRV_RXPRFXMS
#undef Adc_GetPRFXMS
#undef Adc_GetSUFBX
#undef Adc_GetPRFX
#undef Adc_GetFIdPRFX
#undef Adc_GetFIdPRFXMS
#undef Dio_GetPRFX
#undef Dio_GetPRFXMS
#undef Pwmout_SwitchOffFuncPRFXMS
#undef Pwm_OutPRFXMS
#undef Dio_SetPRFXMS
#undef Hbr_SetOutDtyCycPRFXMS
#undef Hbr_GetDiagInfoPRFXMS
#undef HESRV_COMPSENSLOCMSIDPRFXMS
#undef PwmOut_GetErrorInfoPRFXMS
#undef Dio_GetErrorInfoPRFXBX

/*   Second level macros(nesting can be seen below)
   --Absolutely necessary for pre-processor iteration --
   --These macros are identical to the already existing BXMS macros except that it differentiates
     One box twin flow or Master slave twin flow also removed the unwanted doubling of
     local variables */
#undef HESRV_RXPRFXMSINT
#undef Adc_GetPRFXMSINT
#undef Adc_GetSUFBXINT
#undef Adc_GetPRFXINT
#undef Adc_GetFIdPRFXINT
#undef Adc_GetFIdPRFXMSINT
#undef Dio_GetPRFXINT
#undef Dio_GetPRFXMSINT
#undef Pwmout_SwitchOffFuncPRFXMSINT
#undef Pwm_OutPRFXMSINT
#undef Dio_SetPRFXMSINT
#undef DiaActr_ElecHBrdgDiagDefPRFXBX
#undef DiaActr_ElecHBrdgDiagDefPRFXBXINT
#undef Hbr_SetOutDtyCycPRFXMSINT
#undef Hbr_GetDiagInfoPRFXMSINT
#undef HESRV_COMPSENSLOCMSIDPRFXMSINT
#undef PwmOut_GetErrorInfoPRFXMSINT
#undef Dio_GetErrorInfoPRFXBXINT

/* Preprocessor expansion sequence */
/*
expand macro;
while(arguments not followed OR preceeded by ## OR # OR not expandable)
{
    expand arguments;
}

 Macro:
     PRFXX(module,_rPs)
-->> NBXX(module,_rPs)
-->> NBXX(ThrVlv,_rPs)
-->> ThrVlv_rPs

     SUFXX(manf,sens)
     SUFXX(manf,TTrbnUs)
-->> SBXX(manf,TTrbnUs)
-->> SBXX(Exh_uRaw,TTrbnUs)
-->> Exh_uRawTTrbnUs

*/
/**************************************************************************************************/

#undef Adc_GetFIdBXMS
#undef Adc_GetFIdSnglBX
#undef Adc_GetBXMS
#undef Adc_GetBX
#undef Dio_GetBXMS
#undef PwmOut_GetErrorInfoBXMS
#undef Dio_GetErrInfoBXMS
#undef Pwm_OutBXMS
#undef ATS_UpdActrVal8BXMS
#undef ATS_UpdActrValBXMS
#undef ATS_SubsVal8BXMS
#undef ATS_SubsValBXMS
#undef Dio_SwitchOffFuncBXMS
#undef Pwmout_SwitchOffFuncBXMS
#undef Dio_SetBXMS
#undef HESRV_RXBXMS
#undef DSM_RepSignalQualityBXMS
#undef HESRV_COMPSENSLOCMSIDBXMS
#undef ATS_GetStatusBXMS

#undef Pwm_InBX
#undef Pwm_InPerBX

#undef TYPEXX
#undef TYPEXX1PAR
#undef TYPEXX2PAR
#undef TYPEXXFAR
#undef Dio_SetTYPEXMS
#undef Dio_SetTYPEX
#undef Adc_GetTYPEXMS
#undef Adc_GetFIdTYPEXMS
#undef Pwm_OutTYPEXMS
#undef Pwmout_SwitchOffFuncTYPEXMS
#undef ATS_UpdActrValTYPEXMS
#undef PwmOut_GetErrorInfoTYPEXMS
#undef HESRV_COMPSENSLOCMSIDTYPEXMS
#undef HESRV_RXTYPEXMS
#undef LP_AND_SINGLE_CODE

/***** End of undefines from DevLib *****/


/***** Following section of Fixed defines from earlier version of DevLib *****/

/*
 ***************************************************************************************************
 * These defines are need for the new actuator/sensor library macros.
 ***************************************************************************************************
 */

/* These defines are unchanged -- not dependent on twin flow--fixed define */
#define NBXX(var,ext)                                                      var##ext
#define SBXX(mn,var)                                                       mn##var

/* Nesting absolutely necessary !! */
#define PRFXX(var,ext)                                                     NBXX(var,ext)
#define SUFXX(mn,var)                                                      SBXX(mn,var)

/* pre-definition of BXX */
#define PREBXX(var,ext)                                                    BXX(var,ext)
#define PREBXX1PAR(var)													   BXX1PAR(var)
/* Nesting of macros */
#define HESRV_RXPRFXMS(dest, loc_val, com_msg, CalcLoc, Id, ext)                                   \
        HESRV_RXPRFXMSINT(dest, loc_val, com_msg, CalcLoc, Id, ext)

#define Dio_GetPRFX(Id, ext)                                                                       \
        Dio_GetPRFXINT(Id, ext)
#define Dio_GetPRFXINT(Id, ext)                                                                    \
        Dio_Get(Id##ext)
#define Adc_GetPRFXMS(dest, com_msg, Id, ext)                                                      \
        Adc_GetPRFXMSINT(dest, com_msg, Id, ext)

#define Adc_GetSUFBX(dest,Id, ext)                                                                 \
        Adc_GetSUFBXINT(dest,Id, ext)
#define Adc_GetPRFX(Id, ext)                                                                       \
        Adc_GetPRFXINT(Id, ext)
#define Adc_GetPRFXINT(Id, ext)                                                                    \
        Adc_Get(Id##ext)
#define Adc_GetFIdPRFX(Id, ext)                                                                    \
        Adc_GetFIdPRFXINT(Id, ext)
#define Adc_GetFIdPRFXINT(Id, ext)                                                                 \
        Adc_GetFId(Id##ext)

#define Adc_GetFIdPRFXMS( com_msg_in, com_msg_out,Id, ext)                                         \
        Adc_GetFIdPRFXMSINT( com_msg_in, com_msg_out,Id, ext)

#define Dio_GetPRFXMS(dest, com_msg, msg_out, Id, ext)                                             \
        Dio_GetPRFXMSINT(dest, com_msg, msg_out, Id, ext)

#define Dio_GetErrorInfoPRFXBX(Id, ext)                                                            \
        Dio_GetErrorInfoPRFXBXINT(Id, ext)

#define Pwmout_SwitchOffFuncPRFXMS( Id, ext)                                                       \
        Pwmout_SwitchOffFuncPRFXMSINT( Id, ext)

#define Pwm_OutPRFXMS(Id, ext, val, AppPar)                                                        \
        Pwm_OutPRFXMSINT(Id, ext, val, AppPar)

#define Dio_SetPRFXMS(Id, ext, val)                                                                \
        Dio_SetPRFXMSINT( Id, ext, val)
		
#define Hbr_SetOutDtyCycPRFXMS(ID, ext, val) 														\
        Hbr_SetOutDtyCycPRFXMSINT(ID, ext, val) 		

#define DiaActr_ElecHBrdgDiagDefPRFXBX(Id,ext,val)													\
		DiaActr_ElecHBrdgDiagDefPRFXBXINT(Id,ext,val)
#define Hbr_GetDiagInfoPRFXMS(ID, ext, val) 														\
        Hbr_GetDiagInfoPRFXMSINT(ID, ext, val) 		

#define HESRV_COMPSENSLOCMSIDPRFXMS(dest, Id, ext)                                                 \
        HESRV_COMPSENSLOCMSIDPRFXMSINT(dest, Id, ext)

#define PwmOut_GetErrorInfoPRFXMS(dest, com_msg_in, com_msg_out, Id, ext)                          \
        PwmOut_GetErrorInfoPRFXMSINT(dest, com_msg_in, com_msg_out, Id, ext)


/***** End of Fixed defines from DevLib *****/

/**************************************************************************************************/


/*
 ***************************************************************************************************
 * checks of needed defines
 ***************************************************************************************************
 */
/* Check for CODE_SECTION */
#ifndef CODE_SECTION
#error "No Code Section selected"
#endif



/*
 ***************************************************************************************************
 * defines of the macros
 ***************************************************************************************************
 */

#ifdef BX

#if BX == 1
/*
 ***************************************************************************************************
 * defines of the macros for bank 1
 ***************************************************************************************************
 */

/***** Following section of macros for bank1 are from earlier version of HESrv *****/

#define BXX(var,ext) var##B1##ext
#define BXX1PAR(var) var##B1
#define BXX1EXT(ext) B1##ext
#define POPSWT(dest,src) if (HESrv_swtPOpVis_C == BANK1) (dest) = (src);
#define B1_AND_SINGLE_CODE
#define HESRV_BNK BANK1
#define BANKPOINTER 0
#define DiaActr_ElecHBrdgDiagDefPRFXBXINT( Id, ext, val)                                                            \
        DiaActr_ElecHBrdgDiagDef( Id##ext##B1 , val)

/***** End of bank1 macros from HESrv *****/

/***** Following section of macros for bank1 are from earlier version of DevLib *****/

#define Adc_GetFIdBXMS( com_msg_in, com_msg_out,Id, ext)                                           \
 ((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL)) ?                 \
 (com_msg_out##B1=DSM_GetDscPermission(Adc_GetFId(Id##B1##ext))):com_msg_in##B1

#define Adc_GetFIdSnglBX(stAdcPerm,Id,ext)                                                         \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            (stAdcPerm)=DSM_GetDscPermission(Adc_GetFId(Id##B1##ext));                               \
        }
/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Adc_GetFIdPRFXMSINT( com_msg_in, com_msg_out,Id, ext)                                      \
        DSM_GetDscPermission(Adc_GetFId(Id##B1##ext));
#elif (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Adc_GetFIdPRFXMSINT(com_msg_out, com_msg_in, Id, ext)                                                \
 ((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL)) ?                 \
 (com_msg_out##B1=DSM_GetDscPermission(Adc_GetFId(Id##B1##ext))):com_msg_in##B1
#endif

#define Adc_GetBX(dest, Id, ext)                                                                   \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B1 = Adc_Get(Id##B1##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = U_ADC_MIN;                                                                  \
        }

#define Adc_GetSUFBXINT(dest, Id, ext)                                                             \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B1 = Adc_Get(Id##B1##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = U_ADC_MIN;                                                                  \
        }

#define Pwm_InBX(Id, ext, ResPtr)                                                                  \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            Pwm_In(Id##B1##ext, ResPtr);                                                           \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (ResPtr)->Pwmin_tiPeriod = 0;                                                            \
        }

#define Pwm_InPerBX(Id, ext, ResPtr)                                                               \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            Pwm_InPer(Id##B1##ext, ResPtr);                                                        \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (ResPtr)->Pwmin_tiPeriod = 0;                                                            \
        }

/* macro to get the error status */
#define Dio_GetErrInfoBXMS(dest, com_msg_in, com_msg_out, Id, ext)                                 \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        dest##B1 = Dio_GetErrorInfo(Id##B1##ext);                                                  \
        com_msg_out##B1 = dest##B1;                                                                \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        dest##B1 = com_msg_in##B1;                                                                 \
    }

/* Added for the ActrLib_Dig */
#define Dio_GetErrorInfoPRFXBXINT(Id, ext)                                 \
        Dio_GetErrorInfo(Id##B1##ext)

/* macro to get the raw value form the ADC */
#define Adc_GetBXMS(dest, com_msg, Id, ext)                                                        \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B1 = Adc_Get(Id##B1##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = com_msg##B1;                                                                \
        }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Adc_GetPRFXMSINT(dest, com_msg, Id, ext)                                                   \
        (dest) = Adc_Get(Id##B1##ext);
#elif (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Adc_GetPRFXMSINT(dest, com_msg, Id, ext)                                                   \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest = Adc_Get(Id##B1##ext);                                                           \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest = com_msg##B1;                                                                    \
        }
#endif

#define Dio_GetBXMS(dest, com_msg, msg_out, Id, ext)                                               \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B1 = Dio_Get(Id##B1##ext);                                                       \
            msg_out##B1 = dest##B1;                                                                \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = com_msg##B1;                                                                \
        }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Dio_GetPRFXMSINT(dest, com_msg, msg_out, Id, ext)                                          \
        (dest) = Dio_Get(Id##B1##ext);
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Dio_GetPRFXMSINT(dest, com_msg, msg_out, Id, ext)                                          \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest = Dio_Get(Id##B1##ext);                                                           \
            msg_out##B1 = dest;                                                                    \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest = com_msg##B1;                                                                    \
        }
#endif


/* macro to get the error status of the power stage */
#define PwmOut_GetErrorInfoBXMS(dest, com_msg_in, com_msg_out, Id, ext)                            \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        dest##B1 = PwmOut_GetErrorInfo(Id##B1##ext);                                               \
        com_msg_out##B1 = dest##B1;                                                                \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        dest##B1 = com_msg_in##B1;                                                                 \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define PwmOut_GetErrorInfoPRFXMSINT(dest, com_msg_in, com_msg_out, Id, ext)                       \
        (dest) = PwmOut_GetErrorInfo(Id##B1##ext);
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define PwmOut_GetErrorInfoPRFXMSINT(dest, com_msg_in, com_msg_out, Id, ext)                       \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        (dest) = PwmOut_GetErrorInfo(Id##B1##ext);                                                   \
        com_msg_out##B1 = (dest);                                                                    \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        (dest) = com_msg_in##B1;                                                                     \
    }
#endif


/* macro to do the output of the PWM signal */
#define Pwm_OutBXMS(Id, ext, val, AppPar)                                                          \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwm_Out(Id##B1##ext, val##B1, &(AppPar##B1));                                              \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Pwm_OutPRFXMSINT(Id, ext, val, AppPar)                                                     \
        Pwm_Out(Id##B1##ext, (val), &(AppPar));
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Pwm_OutPRFXMSINT(Id, ext, val, AppPar)                                                     \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwm_Out(Id##B1##ext, val, &AppPar);                                                        \
    }
#endif

/* macro to get the desired PWM value */
#define HESRV_RXBXMS(dest, loc_val, com_msg, CalcLoc, Id, ext)                                     \
    if (Id##B1##ext##_MSLOC == HESRV_LOCAL)                                                        \
    {                                                                                              \
        dest##B1 = loc_val##B1;                                                                    \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B1))                 \
        {                                                                                          \
            dest##B1 = com_msg##B1;                                                                \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = loc_val##B1;                                                                \
        }                                                                                          \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define HESRV_RXPRFXMSINT(dest, loc_val, com_msg, CalcLoc, Id, ext)                                \
        (dest) = loc_val##B1;
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define HESRV_RXPRFXMSINT(dest, loc_val, com_msg, CalcLoc, Id, ext)                                \
    if (Id##B1##ext##_MSLOC == HESRV_LOCAL)                                                        \
    {                                                                                              \
        (dest) = loc_val##B1;                                                                        \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B1))                 \
        {                                                                                          \
            (dest) = com_msg##B1;                                                                    \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (dest) = loc_val##B1;                                                                    \
        }                                                                                          \
    }
#endif

/* compares the sensor location and MSid */
#define HESRV_COMPSENSLOCMSIDBXMS(dest, Id, ext)                                                   \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        dest##B1 = TRUE;                                                                           \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        dest##B1 = FALSE;                                                                          \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define HESRV_COMPSENSLOCMSIDPRFXMSINT(dest, Id, ext)                                              \
        (dest) = TRUE;
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define HESRV_COMPSENSLOCMSIDPRFXMSINT(dest, Id, ext)                                              \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        (dest) = TRUE;                                                                               \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        (dest) = FALSE;                                                                              \
    }
#endif


/* macro to do the output of the ATS signal */
#define ATS_UpdActrVal8BXMS(val, Id, ext)                                                          \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_UpdActrVal8(val, Id##B1##ext);                                                         \
    }

/* macro to do the output of the ATS signal */
#define ATS_UpdActrValBXMS(val, Id, ext)                                                           \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_UpdActrVal( val##B1 ,Id##B1##ext);                                                     \
    }


/* macro to substitute the request status with  ATS signal */
#define ATS_SubsVal8BXMS(val, Id, ext)                                                             \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_SubsVal8( val, Id##B1##ext);                                                           \
    }

#define ATS_SubsValBXMS(val, Id, ext)                                                              \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_SubsVal( &(val##B1) ,Id##B1##ext);                                                     \
    }

/* macro for dio switch off */
#define Dio_SwitchOffFuncBXMS(Id, ext)                                                             \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Dio_SwitchOffFunc( Id##B1##ext);                                                           \
    }

#define Pwmout_SwitchOffFuncBXMS( Id, ext)                                                         \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwmout_SwitchOffFunc( Id##B1##ext);                                                        \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY==HESRV_ONEBOX)
#define Pwmout_SwitchOffFuncPRFXMSINT( Id, ext)                                                    \
        Pwmout_SwitchOffFunc( Id##B1##ext);
#elif (HESRV_HETYP_SY==HESRV_MASTERSLAVE)
#define Pwmout_SwitchOffFuncPRFXMSINT( Id, ext)                                                    \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwmout_SwitchOffFunc( Id##B1##ext);                                                        \
    }
#endif

/* macro for dio set output  */
#define Dio_SetBXMS( Id, ext, val)                                                                 \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Dio_Set( Id##B1##ext , val);                                                               \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY==HESRV_ONEBOX)
#define Dio_SetPRFXMSINT( Id, ext, val)                                                            \
        Dio_Set( Id##B1##ext , val);
#define Hbr_SetOutDtyCycPRFXMSINT( Id, ext, val)                                                    \
        Hbr_SetOutDtyCyc( Id##B1##ext , val);		

#define Hbr_GetDiagInfoPRFXMSINT( Id, ext, val)                                                    \
        Hbr_GetDiagInfo( Id##B1##ext , val);		


#elif (HESRV_HETYP_SY==HESRV_MASTERSLAVE)
#define Dio_SetPRFXMSINT( Id, ext, val)                                                            \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Dio_Set( Id##B1##ext , val);                                                               \
    }

#define Hbr_SetOutDtyCycPRFXMSINT( Id, ext, val)                                                            \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Hbr_SetOutDtyCyc( Id##B1##ext , val);                                                               \
    }
	
#define Hbr_GetDiagInfoPRFXMSINT( Id, ext, val)                                                            \
    if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Hbr_GetDiagInfo( Id##B1##ext , val);                                                               \
    }	
#endif


#ifdef TYPEX
    /* Defines for Low pressure */
    #if (TYPEX == LOWPRESSURE)
        /* macro to redouble the code parts */
        #define LP_AND_SINGLE_CODE 1
        #define TYPEXX1PAR(var) var##LP##B1
        #define TYPEXX2PAR(var,ext1) var##LP##ext1##B1
        #define TYPEXX(var, ext1, ext2) var##LP##ext1##B1##ext2
        #define TYPEXXFAR(var, ext1, ext2) var##LP##ext1##B2##ext2

        /* macro to control the digital outputs */
        #define Dio_SetTYPEXMS(Id, ext, val)                                                       \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) ||                                          \
               (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))                                             \
            {                                                                                      \
                Dio_Set(Id##LPB1##ext, val);                                                       \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                ;                                                                                  \
            }

        /* macro to control the digital outputs */
        #define Dio_SetTYPEX(Id, ext, val) Dio_Set(Id##LPB1##ext, val);                                                       \
        /* macro to read the analog inputs */
        #define Adc_GetTYPEXMS(dest, com_msg, Id, ext)                                             \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) ||                                          \
               (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))                                             \
            {                                                                                      \
                dest##LPB1 = Adc_Get(Id##LPB1##ext);                                               \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                dest##LPB1 = com_msg##LPB1;                                                        \
            }

        #define Adc_GetFIdTYPEXMS(Id, ext)                                                         \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) ||                                          \
               (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))                                             \
            {                                                                                      \
                Adc_GetFId(Id##LPB1##ext);                                                         \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                ;                                                                                  \
            }

        /* macro to control the digital outputs */
        #define Pwm_OutTYPEXMS(Id, ext, val, par)                                                  \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) ||                                          \
               (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))                                             \
            {                                                                                      \
                Pwm_Out(Id##LPB1##ext, val, &(Id##LP##par##B1));                                   \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                ;                                                                                  \
            }

        #define Pwmout_SwitchOffFuncTYPEXMS(Id, ext)                                               \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) ||                                          \
               (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))                                             \
            {                                                                                      \
                Pwmout_SwitchOffFunc(Id##LPB1##ext);                                               \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                ;                                                                                  \
            }


        /* macro to substitute the actuator value from the tester */
        #define ATS_UpdActrValTYPEXMS(val, Id, ext)                                                \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) ||                                          \
               (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))                                             \
            {                                                                                      \
                ATS_UpdActrVal(val, Id##LPB1##ext);                                                \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                ;                                                                                  \
            }

        /* macro to get the error status of the power stage */
        #define PwmOut_GetErrorInfoTYPEXMS(dest, com_msg_in, com_msg_out, Id, ext)                 \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) || (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))  \
            {                                                                                      \
                dest##LPB1 = PwmOut_GetErrorInfo(Id##LPB1##ext);                                   \
                Id##LP##com_msg_out##B1 = dest##LPB1;                                              \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                dest##LPB1 = com_msg_in##LPB1;                                                     \
            }

        /* compares the sensor location and MSid */
        #define HESRV_COMPSENSLOCMSIDTYPEXMS(dest, Id, ext)                                        \
            if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) || (Id##LPB1##ext##_MSLOC == HESRV_LOCAL))  \
            {                                                                                      \
                dest##LPB1 = TRUE;                                                                 \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                dest##LPB1 = FALSE;                                                                \
            }

        /* macro to get the setpoint PWM value */
        #define HESRV_RXTYPEXMS(dest, Id, ext, com_msg, src_msg, CalcLoc)                          \
            if (Id##LPB1##ext##_MSLOC == HESRV_LOCAL)                                              \
            {                                                                                      \
                (dest) = Id##LP##src_msg##B1;                                                        \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                if((HESrv_stMSid == Id##LPB1##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B1))       \
                {                                                                                  \
                    (dest) = com_msg##LPB1;                                                          \
                }                                                                                  \
                else                                                                               \
                {                                                                                  \
                    (dest) = Id##LP##src_msg##B1;                                                    \
                }                                                                                  \
            }
    #else
        #error "Wrong definition of TYPEX"
    #endif
#else

    /* Only normal EGR */
    #define TYPEXX1PAR(var) var##B1
    #define TYPEXX2PAR(var, ext1) var##ext1##B1
    #define TYPEXX(var, ext1, ext2) var##ext1##B1##ext2
    #define TYPEXXFAR(var, ext1, ext2) var##ext1##B2##ext2

    /* macro to control the digital outputs */
    #define Dio_SetTYPEXMS(Id, ext, val)                                                           \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) ||                                                \
           (Id##B1##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Dio_Set(Id##B1##ext, val);                                                             \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to control the digital outputs */
    #define Dio_SetTYPEX(Id, ext, val)  Dio_Set(Id##B1##ext, val);                                                             \
    /* macro to read the analog inputs */
    #define Adc_GetTYPEXMS(dest, com_msg, Id, ext)                                                 \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) ||                                                \
           (Id##B1##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            dest##B1 = Adc_Get(Id##B1##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = com_msg##B1;                                                                \
        }

    #define Adc_GetFIdTYPEXMS(Id, ext)                                                             \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) ||                                                \
           (Id##B1##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Adc_GetFId(Id##B1##ext);                                                               \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to control the digital outputs */
    #define Pwm_OutTYPEXMS(Id, ext, val, par)                                                      \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) ||                                                \
           (Id##B1##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Pwm_Out(Id##B1##ext, val, &(Id##par##B1));                                             \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    #define Pwmout_SwitchOffFuncTYPEXMS(Id, ext)                                                   \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) ||                                                \
           (Id##B1##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Pwmout_SwitchOffFunc(Id##B1##ext);                                                     \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }
    /* macro to substitute the actuator value from the tester */
    #define ATS_UpdActrValTYPEXMS(val, Id, ext)                                                    \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) ||                                                \
           (Id##B1##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            ATS_UpdActrVal(val, Id##B1##ext);                                                      \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to get the error status of the power stage */
    #define PwmOut_GetErrorInfoTYPEXMS(dest, com_msg_in, com_msg_out, Id, ext)                     \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B1 = PwmOut_GetErrorInfo(Id##B1##ext);                                           \
            Id##com_msg_out##B1 = dest##B1;                                                        \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = com_msg_in##B1;                                                             \
        }

    /* compares the sensor location and MSid */
    #define HESRV_COMPSENSLOCMSIDTYPEXMS(dest, Id, ext)                                            \
        if((HESrv_stMSid == Id##B1##ext##_MSLOC) || (Id##B1##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B1 = TRUE;                                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B1 = FALSE;                                                                      \
        }

    /* macro to get the setpoint PWM value */
    #define HESRV_RXTYPEXMS(dest, Id, ext, com_msg, src_msg, CalcLoc)                              \
        if (Id##B1##ext##_MSLOC == HESRV_LOCAL)                                                    \
        {                                                                                          \
            (dest) = Id##src_msg##B1;                                                                \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            if((HESrv_stMSid == Id##B1##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B1))             \
            {                                                                                      \
                (dest) = com_msg##B1;                                                                \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                (dest) = Id##src_msg##B1;                                                            \
            }                                                                                      \
        }

#endif

/***** End of bank1 macros from DevLib *****/

#elif BX == 2
/*
 ***************************************************************************************************
 * defines of the macros for bank 2
 ***************************************************************************************************
 */

/***** Following section of macros for bank2 are from earlier version of HESrv *****/

 #define BXX(var,ext) var##B2##ext
#define BXX1PAR(var) var##B2
#define BXX1EXT(ext) B2##ext
#define POPSWT(dest,src) if (HESrv_swtPOpVis_C == BANK2) (dest) = (src);
#define B2_AND_SINGLE_CODE
#define HESRV_BNK BANK2
#define BANKPOINTER 1
#define DiaActr_ElecHBrdgDiagDefPRFXBXINT( Id, ext, val)                                                            \
        DiaActr_ElecHBrdgDiagDef( Id##ext##B2 , val)
/***** End of bank2 macros from HESrv *****/

/***** Following section of macros for bank2 are from earlier version of DevLib *****/

#define Adc_GetFIdBXMS( com_msg_in, com_msg_out,Id, ext)                                           \
 ((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL)) ?                 \
 (com_msg_out##B2=DSM_GetDscPermission(Adc_GetFId(Id##B2##ext))):com_msg_in##B2

#define Adc_GetFIdSnglBX(stAdcPerm,Id,ext)                                                         \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            (stAdcPerm) = DSM_GetDscPermission(Adc_GetFId(Id##B2##ext));                               \
        }
/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Adc_GetFIdPRFXMSINT( com_msg_in, com_msg_out,Id, ext)                                      \
        DSM_GetDscPermission(Adc_GetFId(Id##B2##ext));
#elif (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Adc_GetFIdPRFXMSINT(com_msg_out, com_msg_in, Id, ext)                                                \
 ((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL)) ?                 \
 (com_msg_out##B2=DSM_GetDscPermission(Adc_GetFId(Id##B2##ext))):com_msg_in##B2
#endif


#define Adc_GetBX(dest, Id, ext)                                                                   \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B2 = Adc_Get(Id##B2##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = U_ADC_MIN;                                                                  \
        }

#define Adc_GetSUFBXINT(dest, Id, ext)                                                             \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B2 = Adc_Get(Id##B2##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = U_ADC_MIN;                                                                  \
        }

#define Pwm_InBX(Id, ext, ResPtr)                                                                  \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            Pwm_In(Id##B2##ext, ResPtr);                                                           \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (ResPtr)->Pwmin_tiPeriod = 0;                                                            \
        }

#define Pwm_InPerBX(Id, ext, ResPtr)                                                               \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            Pwm_InPer(Id##B2##ext, ResPtr);                                                        \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (ResPtr)->Pwmin_tiPeriod = 0;                                                            \
        }

/* macro to get the error status */
#define Dio_GetErrInfoBXMS(dest, com_msg_in, com_msg_out, Id, ext)                                 \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        dest##B2 = Dio_GetErrorInfo(Id##B2##ext);                                                  \
        com_msg_out##B2 = dest##B2;                                                                \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        dest##B2 = com_msg_in##B2;                                                                 \
    }

/* Added for the ActrLib_Dig */
#define Dio_GetErrorInfoPRFXBXINT(Id, ext)                                 \
        Dio_GetErrorInfo(Id##B2##ext)

/* macro to get the raw value form the ADC */
#define Adc_GetBXMS(dest, com_msg, Id, ext)                                                        \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B2 = Adc_Get(Id##B2##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = com_msg##B2;                                                                \
        }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Adc_GetPRFXMSINT(dest, com_msg, Id, ext)                                                   \
        (dest) = Adc_Get(Id##B2##ext);
#elif (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Adc_GetPRFXMSINT(dest, com_msg, Id, ext)                                                   \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            (dest) = Adc_Get(Id##B2##ext);                                                           \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (dest) = com_msg##B2;                                                                    \
        }
#endif

#define Dio_GetBXMS(dest, com_msg, msg_out, Id, ext)                                               \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B2 = Dio_Get(Id##B2##ext);                                                       \
            msg_out##B2 = dest##B2;                                                                \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = com_msg##B2;                                                                \
        }


/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Dio_GetPRFXMSINT(dest, com_msg, msg_out, Id, ext)                                          \
        (dest) = Dio_Get(Id##B2##ext);
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Dio_GetPRFXMSINT(dest, com_msg, msg_out, Id, ext)                                          \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            (dest) = Dio_Get(Id##B2##ext);                                                         \
            msg_out##B2 = (dest);                                                                  \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (dest) = com_msg##B2;                                                                  \
        }
#endif


/* macro to get the error status of the power stage */
#define PwmOut_GetErrorInfoBXMS(dest, com_msg_in, com_msg_out, Id, ext)                            \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        dest##B2 = PwmOut_GetErrorInfo(Id##B2##ext);                                               \
        com_msg_out##B2 = dest##B2;                                                                \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        dest##B2 = com_msg_in##B2;                                                                 \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define PwmOut_GetErrorInfoPRFXMSINT(dest, com_msg_in, com_msg_out, Id, ext)                       \
        (dest) = PwmOut_GetErrorInfo(Id##B2##ext);
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define PwmOut_GetErrorInfoPRFXMSINT(dest, com_msg_in, com_msg_out, Id, ext)                       \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        (dest) = PwmOut_GetErrorInfo(Id##B2##ext);                                                 \
        com_msg_out##B2 = (dest);                                                                  \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        (dest) = com_msg_in##B2;                                                                   \
    }
#endif

/* macro to do the output of the PWM signal */
#define Pwm_OutBXMS(Id, ext, val, AppPar)                                                          \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwm_Out(Id##B2##ext, val##B2, &(AppPar##B2));                                              \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define Pwm_OutPRFXMSINT(Id, ext, val, AppPar)                                                     \
        Pwm_Out(Id##B2##ext, (val), &(AppPar));
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define Pwm_OutPRFXMSINT(Id, ext, val, AppPar)                                                     \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwm_Out(Id##B2##ext, (val), &(AppPar));                                                    \
    }
#endif

/* macro to get the desired PWM value */
#define HESRV_RXBXMS(dest, loc_val, com_msg, CalcLoc, Id, ext)                                     \
    if (Id##B2##ext##_MSLOC == HESRV_LOCAL)                                                        \
    {                                                                                              \
        dest##B2 = loc_val##B2;                                                                    \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B2))                 \
        {                                                                                          \
            dest##B2 = com_msg##B2;                                                                \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = loc_val##B2;                                                                \
        }                                                                                          \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define HESRV_RXPRFXMSINT(dest, loc_val, com_msg, CalcLoc, Id, ext)                                \
        (dest) = loc_val##B2;
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define HESRV_RXPRFXMSINT(dest, loc_val, com_msg, CalcLoc, Id, ext)                                \
    if (Id##B2##ext##_MSLOC == HESRV_LOCAL)                                                        \
    {                                                                                              \
        (dest) = loc_val##B2;                                                                      \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B2))                 \
        {                                                                                          \
            (dest) = com_msg##B1;                                                                  \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            (dest) = loc_val##B1;                                                                  \
        }                                                                                          \
    }
#endif


/* compares the sensor location and MSid */
#define HESRV_COMPSENSLOCMSIDBXMS(dest, Id, ext)                                                   \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        dest##B2 = TRUE;                                                                           \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        dest##B2 = FALSE;                                                                          \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY == HESRV_ONEBOX)
#define HESRV_COMPSENSLOCMSIDPRFXMSINT(dest, Id, ext)                                              \
        (dest) = TRUE;
#elif(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#define HESRV_COMPSENSLOCMSIDPRFXMSINT(dest, Id, ext)                                              \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        (dest) = TRUE;                                                                             \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        (dest) = FALSE;                                                                            \
    }
#endif

/* macro to do the output of the ATS signal */
#define ATS_UpdActrVal8BXMS(val, Id, ext)                                                          \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_UpdActrVal8(val, Id##B2##ext);                                                         \
    }

/* macro to do the output of the ATS signal */
#define ATS_UpdActrValBXMS(val, Id, ext)                                                           \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_UpdActrVal( val##B2 ,Id##B2##ext);                                                     \
    }


/* macro to substitute the request status with  ATS signal */
#define ATS_SubsVal8BXMS(val, Id, ext)                                                             \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_SubsVal8( val, Id##B2##ext);                                                           \
    }

#define ATS_SubsValBXMS(val, Id, ext)                                                              \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        ATS_SubsVal( &(val##B2) ,Id##B2##ext);                                                     \
    }

/* macro for dio switch off */
#define Dio_SwitchOffFuncBXMS(Id, ext)                                                             \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Dio_SwitchOffFunc( Id##B2##ext);                                                           \
    }

#define Pwmout_SwitchOffFuncBXMS( Id, ext)                                                         \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwmout_SwitchOffFunc( Id##B2##ext);                                                        \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY==HESRV_ONEBOX)
#define Pwmout_SwitchOffFuncPRFXMSINT( Id, ext)                                                    \
        Pwmout_SwitchOffFunc( Id##B2##ext);
#elif (HESRV_HETYP_SY==HESRV_MASTERSLAVE)
#define Pwmout_SwitchOffFuncPRFXMSINT( Id, ext)                                                    \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Pwmout_SwitchOffFunc( Id##B2##ext);                                                        \
    }
#endif

/* macro for dio set output  */
#define Dio_SetBXMS( Id, ext, val)                                                                 \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Dio_Set( Id##B2##ext , val);                                                               \
    }

/* Added newly for the ActrLib */
#if (HESRV_HETYP_SY==HESRV_ONEBOX)
#define Dio_SetPRFXMSINT( Id, ext, val)                                                            \
        Dio_Set( Id##B2##ext , val);
#define Hbr_SetOutDtyCycPRFXMSINT( Id, ext, val)                                                   \
        Hbr_SetOutDtyCyc( Id##B2##ext , val);		

#define Hbr_GetDiagInfoPRFXMSINT( Id, ext, val)                                                   \
        Hbr_GetDiagInfo( Id##B2##ext , val);		

#elif (HESRV_HETYP_SY==HESRV_MASTERSLAVE)
#define Dio_SetPRFXMSINT( Id, ext, val)                                                            \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Dio_Set( Id##B2##ext , val);                                                               \
    }

#define Hbr_SetOutDtyCycPRFXMSINT( Id, ext, val)                                                            \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Hbr_SetOutDtyCyc( Id##B2##ext , val);                                                               \
    }


#define Hbr_GetDiagInfoPRFXMSINT( Id, ext, val)                                                            \
    if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))              \
    {                                                                                              \
        Hbr_GetDiagInfo( Id##B2##ext , val);                                                               \
    }
#endif


#ifdef TYPEX

    /* Defines for Low pressure */
    #if TYPEX == LOWPRESSURE

    #define LP_AND_SINGLE_CODE 1
    /* macro to redouble the code parts */
    #define TYPEXX1PAR(var) var##LP##B2
    #define TYPEXX2PAR(var, ext1) var##LP##ext1##B2
    #define TYPEXX(var, ext1, ext2) var##LP##ext1##B2##ext2
    #define TYPEXXFAR(var, ext1, ext2) var##LP##ext1##B1##ext2

    /* macro to control the digital outputs */
    #define Dio_SetTYPEXMS(Id, ext, val)                                                           \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) ||                                              \
           (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))                                                 \
        {                                                                                          \
            Dio_Set(Id##LPB2##ext, val);                                                           \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to control the digital outputs */
    #define Dio_SetTYPEX(Id, ext, val)  Dio_Set(Id##LPB2##ext, val);                                                           \
    /* macro to read the analog inputs */
    #define Adc_GetTYPEXMS(dest, com_msg, Id, ext)                                                 \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) ||                                              \
           (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))                                                 \
        {                                                                                          \
            dest##LPB2 = Adc_Get(Id##LPB2##ext);                                                   \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##LPB2 = com_msg##LPB2;                                                            \
        }

    #define Adc_GetFIdTYPEXMS(Id, ext)                                                             \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) ||                                              \
           (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))                                                 \
        {                                                                                          \
            Adc_GetFId(Id##LPB2##ext);                                                             \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to control the digital outputs */
    #define Pwm_OutTYPEXMS(Id, ext, val, par)                                                      \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) ||                                              \
           (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))                                                 \
        {                                                                                          \
            Pwm_Out(Id##LPB2##ext, val, &(Id##LP##par##B2));                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    #define Pwmout_SwitchOffFuncTYPEXMS(Id, ext)                                                   \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) ||                                              \
           (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))                                                 \
        {                                                                                          \
            Pwmout_SwitchOffFunc(Id##LPB2##ext);                                                   \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to substitute the actuator value from the tester */
    #define ATS_UpdActrValTYPEXMS(val, Id, ext)                                                    \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) ||                                              \
           (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))                                                 \
        {                                                                                          \
            ATS_UpdActrVal(val, Id##LPB2##ext);                                                    \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to get the error status of the power stage */
    #define PwmOut_GetErrorInfoTYPEXMS(dest, com_msg_in, com_msg_out, Id, ext)                     \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) || (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))      \
        {                                                                                          \
            dest##LPB2 = PwmOut_GetErrorInfo(Id##LPB2##ext);                                       \
            Id##LP##com_msg_out##B2 = dest##LPB2;                                                  \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##LPB2 = com_msg_in##LPB2;                                                         \
        }

    /* compares the sensor location and MSid */
    #define HESRV_COMPSENSLOCMSIDTYPEXMS(dest, Id, ext)                                            \
        if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) || (Id##LPB2##ext##_MSLOC == HESRV_LOCAL))      \
        {                                                                                          \
            dest##LPB2 = TRUE;                                                                     \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##LPB2 = FALSE;                                                                    \
        }

    /* macro to get the setpoint PWM value */
    #define HESRV_RXTYPEXMS(dest, Id, ext, com_msg, src_msg, CalcLoc)                              \
        if (Id##LPB2##ext##_MSLOC == HESRV_LOCAL)                                                  \
        {                                                                                          \
            (dest) = Id##LP##src_msg##B2;                                                          \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            if((HESrv_stMSid == Id##LPB2##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B2))           \
            {                                                                                      \
                (dest) = com_msg##LPB2;                                                            \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                (dest) = Id##LP##src_msg##B2;                                                      \
            }                                                                                      \
        }

    #else
        #error "Wrong definition of TYPEX"
    #endif

#else
    /* Only normal EGR */
    #define TYPEXX1PAR(var) var##B2
    #define TYPEXX2PAR(var, ext1) var##ext1##B2
    #define TYPEXX(var, ext1, ext2) var##ext1##B2##ext2
    #define TYPEXXFAR(var, ext1, ext2) var##ext1##B1##ext2

    /* macro to control the digital outputs */
    #define Dio_SetTYPEXMS(Id, ext, val)                                                           \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) ||                                                \
           (Id##B2##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Dio_Set(Id##B2##ext, val);                                                             \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to control the digital outputs */
    #define Dio_SetTYPEX(Id, ext, val)  Dio_Set(Id##B2##ext, val);                                                             \
    /* macro to read the analog inputs */
    #define Adc_GetTYPEXMS(dest, com_msg, Id, ext)                                                 \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) ||                                                \
           (Id##B2##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            dest##B2 = Adc_Get(Id##B2##ext);                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = com_msg##B2;                                                                \
        }

    #define Adc_GetFIdTYPEXMS(Id, ext)                                                             \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) ||                                                \
           (Id##B2##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Adc_GetFId(Id##B2##ext);                                                               \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to control the digital outputs */
    #define Pwm_OutTYPEXMS(Id, ext, val, par)                                                      \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) ||                                                \
           (Id##B2##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Pwm_Out(Id##B2##ext, val, &(Id##par##B2));                                             \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    #define Pwmout_SwitchOffFuncTYPEXMS(Id, ext)                                                   \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) ||                                                \
           (Id##B2##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            Pwmout_SwitchOffFunc(Id##B2##ext);                                                     \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }
    /* macro to substitute the actuator value from the tester */
    #define ATS_UpdActrValTYPEXMS(val, Id, ext)                                                    \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) ||                                                \
           (Id##B2##ext##_MSLOC == HESRV_LOCAL))                                                   \
        {                                                                                          \
            ATS_UpdActrVal(val, Id##B2##ext);                                                      \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            ;                                                                                      \
        }

    /* macro to get the error status of the power stage */
    #define PwmOut_GetErrorInfoTYPEXMS(dest, com_msg_in, com_msg_out, Id, ext)                     \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B2 = PwmOut_GetErrorInfo(Id##B2##ext);                                           \
            Id##com_msg_out##B2 = dest##B2;                                                        \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = com_msg_in##B2;                                                             \
        }

    /* compares the sensor location and MSid */
    #define HESRV_COMPSENSLOCMSIDTYPEXMS(dest, Id, ext)                                            \
        if((HESrv_stMSid == Id##B2##ext##_MSLOC) || (Id##B2##ext##_MSLOC == HESRV_LOCAL))          \
        {                                                                                          \
            dest##B2 = TRUE;                                                                       \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            dest##B2 = FALSE;                                                                      \
        }

    /* macro to get the setpoint PWM value */
    #define HESRV_RXTYPEXMS(dest, Id, ext, com_msg, src_msg, CalcLoc)                              \
        if (Id##B2##ext##_MSLOC == HESRV_LOCAL)                                                    \
        {                                                                                          \
            (dest) = Id##src_msg##B2;                                                                \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            if((HESrv_stMSid == Id##B2##ext##_MSLOC) && (HESrv_stMSid != CalcLoc##B1))             \
            {                                                                                      \
                (dest) = com_msg##B2;                                                                \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                (dest) = Id##src_msg##B2;                                                            \
            }                                                                                      \
        }


#endif

/***** End of bank2 macros from DevLib *****/

#else

#error "Wrong definition of BX"

#endif

#else

/*
 ***************************************************************************************************
 * defines of the macros for one-flow
 ***************************************************************************************************
 */

/***** Following section of one-flow macros are from earlier version of HESrv *****/

#define BXX(var,ext) var##ext
/*MISRA RULE 19.10 VIOLATION: var is a variable name, if (var) is used the macro returns with
                              additional parenthesis, which will cause a failure.             */
#define BXX1PAR(var) var
#define BXX1EXT(ext) ext
#define POPSWT(dest,src) (dest) = (src);
#define B1_AND_SINGLE_CODE
#define B2_AND_SINGLE_CODE
#define HESRV_BNK BANK1
#define DiaActr_ElecHBrdgDiagDefPRFXBXINT( Id, ext, val)                                                            \
        DiaActr_ElecHBrdgDiagDef( Id##ext , val)
/***** End of one-flow macros from HESrv *****/


/***** Following section of one-flow macros are from earlier version of DevLib *****/

#define Adc_GetFIdBXMS( com_msg_in, com_msg_out,Id, ext)                                           \
        DSM_GetDscPermission(Adc_GetFId(Id##ext))
#define Adc_GetFIdSnglBX( stAdcPerm, Id, ext)                                                      \
        (stAdcPerm) = DSM_GetDscPermission(Adc_GetFId(Id##ext))

/* Added newly for the ActrLib */
#define Adc_GetFIdPRFXMSINT( com_msg_in, com_msg_out,Id, ext)                                      \
        DSM_GetDscPermission(Adc_GetFId(Id##ext))

#define Dio_GetErrInfoBXMS( dest, com_msg_in, com_msg_out, Id, ext)                                \
        (dest) = Dio_GetErrorInfo(Id##ext);

/* Added for the ActrLib_Dig */
#define Dio_GetErrorInfoPRFXBXINT(Id, ext)                                                         \
        Dio_GetErrorInfo(Id##ext)

/* macro to get the raw value form the ADC */
#define Adc_GetBXMS(dest,com_msg,Id,ext)                                                           \
        (dest) = Adc_Get(Id##ext);

/* Added newly for the ActrLib */
#define Adc_GetPRFXMSINT(dest,com_msg,Id,ext)                                                      \
        (dest) = Adc_Get(Id##ext);

#define Pwm_InBX(Id, ext, ResPtr)                                                                  \
        Pwm_In(Id##ext, ResPtr);

#define Pwm_InPerBX(Id, ext, ResPtr)                                                               \
        Pwm_InPer(Id##ext, ResPtr);

/* macro to get the raw value form the ADC */
#define Adc_GetBX(dest, Id, ext)                                                                   \
        (dest) = Adc_Get(Id##ext);

/* macro to get the raw value form the ADC */
#define Adc_GetSUFBXINT(dest, Id, ext)                                                             \
        (dest) = Adc_Get(Id##ext);

/* macro to get the error status of the power stage */
#define PwmOut_GetErrorInfoBXMS(dest, com_msg_in, com_msg_out, Id, ext)                            \
        (dest) = PwmOut_GetErrorInfo(Id##ext);

/* Added newly for the ActrLib */
#define PwmOut_GetErrorInfoPRFXMSINT(dest, com_msg_in, com_msg_out, Id, ext)                       \
        (dest) = PwmOut_GetErrorInfo(Id##ext);

/* macro to do the output of the PWM signal */
#define Pwm_OutBXMS(Id, ext, val, AppPar)                                                          \
        Pwm_Out(Id##ext, val, &(AppPar));

/* Added newly for the ActrLib */
#define Pwm_OutPRFXMSINT(Id, ext, val, AppPar)                                                     \
        Pwm_Out(Id##ext, val, &(AppPar));

/* macro to do the output of the ATS signal */
#define ATS_UpdActrVal8BXMS( val, Id, ext)                                                         \
        ATS_UpdActrVal8( val ,Id##ext);

/* macro to do the output of the ATS signal */
#define ATS_UpdActrValBXMS( val, Id, ext)                                                          \
        ATS_UpdActrVal( val ,Id##ext);

/* macro to substitute the request status with  ATS signal */
#define ATS_SubsVal8BXMS(val, Id, ext)                                                             \
        ATS_SubsVal8( val ,Id##ext);

#define ATS_SubsValBXMS(val, Id, ext)                                                              \
        ATS_SubsVal( &(val) ,Id##ext);

/* macro for dio switch off */
#define Dio_SwitchOffFuncBXMS( Id, ext)                                                            \
        Dio_SwitchOffFunc( Id##ext);

#define Pwmout_SwitchOffFuncBXMS( Id, ext)                                                         \
        Pwmout_SwitchOffFunc( Id##ext);

/* Added newly for the ActrLib */
#define Pwmout_SwitchOffFuncPRFXMSINT( Id, ext)                                                    \
        Pwmout_SwitchOffFunc( Id##ext);

/* macro for dio set output  */
#define Dio_SetBXMS( Id, ext, val)                                                                 \
        Dio_Set( Id##ext , val);

/* Added newly for the ActrLib */
#define Dio_SetPRFXMSINT( Id, ext, val)                                                            \
        Dio_Set( Id##ext , val);

#define Hbr_SetOutDtyCycPRFXMSINT( Id, ext, val)                                                   \
        Hbr_SetOutDtyCyc( Id##ext , val);		

#define Hbr_GetDiagInfoPRFXMSINT( Id, ext, val)                                                   \
        Hbr_GetDiagInfo( Id##ext , val);		

/* macro to get the raw digital input from the hardware  */
#define Dio_GetBXMS(dest, com_msg, msg_out, Id, ext)                                               \
        (dest) = Dio_Get(Id##ext);

/* Added newly for the ActrLib */
#define Dio_GetPRFXMSINT(dest, com_msg, msg_out, Id, ext)                                          \
        (dest) = Dio_Get(Id##ext);

/* macro to get the desired PWM value */
#define HESRV_RXBXMS(dest, loc_val, com_msg, CalcLoc, Id, ext)                                     \
        (dest) = (loc_val);

/* Added newly for the ActrLib */
#define HESRV_RXPRFXMSINT(dest, loc_val, com_msg, CalcLoc, Id, ext)                                \
        (dest) = (loc_val);

/* compares the sensor location and MSid */
#define HESRV_COMPSENSLOCMSIDBXMS(dest, Id, ext)                                                   \
        (dest) = TRUE;

/* Added newly for the ActrLib */
#define HESRV_COMPSENSLOCMSIDPRFXMSINT(dest, Id, ext)                                              \
        (dest) = TRUE;

#ifdef TYPEX
    /* Defines for Low pressure */
    #if TYPEX == LOWPRESSURE

         #define LP_AND_SINGLE_CODE 1

        /* macro to redouble the code parts */
        #define TYPEXX1PAR(var) var##LP
        #define TYPEXX2PAR(var, ext1) var##LP##ext1
        #define TYPEXX(var, ext1, ext2) var##LP##ext1##ext2
        #define TYPEXXFAR(var, ext1, ext2) var##LP##ext1##ext2

        /* macro to control the digital outputs */
        #define Dio_SetTYPEXMS(Id, ext, val)                                                       \
                Dio_Set(Id##LP##ext, val);

        /* macro to control the digital outputs */
        #define Dio_SetTYPEX(Id, ext, val)                                                         \
                Dio_Set(Id##LP##ext, val);
        /* macro to read the analog inputs */
        #define Adc_GetTYPEXMS(dest, com_msg, Id, ext)                                             \
                dest##LP = Adc_Get(Id##LP##ext);

        #define Adc_GetFIdTYPEXMS(Id, ext)                                                         \
                Adc_GetFId(Id##LP##ext);

        /* macro to control the digital outputs */
        #define Pwm_OutTYPEXMS(Id, ext, val, par)                                                  \
                Pwm_Out(Id##LP##ext, val, &Id##LP##par);

        #define Pwmout_SwitchOffFuncTYPEXMS(Id, ext)                                               \
                Pwmout_SwitchOffFunc(Id##LP##ext);

        /* macro to substitute the actuator value from the tester */
        #define ATS_UpdActrValTYPEXMS(val, Id, ext)                                                \
                ATS_UpdActrVal(val, Id##LP##ext);

        /* macro to get the error status of the power stage */
        #define PwmOut_GetErrorInfoTYPEXMS(dest, com_msg_in, com_msg_out, Id, ext)                 \
                dest##LP = PwmOut_GetErrorInfo(Id##LP##ext);

        /* compares the sensor location and MSid */
        #define HESRV_COMPSENSLOCMSIDTYPEXMS(dest, Id, ext)                                        \
                dest##LP = TRUE;

        #define HESRV_RXTYPEXMS(dest, Id, ext, com_msg, src_msg, CalcLoc)                          \
                (dest) = Id##LP##src_msg;

    #else
        #error "Wrong definition of TYPEX"

    #endif

#else
    /* Only normal EGR */
    /*MISRA RULE 19.10 VIOLATION: var is a variable name, if (var) is used the macro returns with
                              additional parenthesis, which will cause a failure.             */
    #define TYPEXX1PAR(var) var

    #define TYPEXX2PAR(var, ext1) var##ext1
    #define TYPEXX(var, ext1, ext2) var##ext1##ext2
    #define TYPEXXFAR(var, ext1, ext2) var##ext1##ext2
        /* macro to control the digital outputs */
        #define Dio_SetTYPEXMS(Id, ext, val)                                                       \
                Dio_Set(Id##ext, val);

        /* macro to control the digital outputs */
        #define Dio_SetTYPEX(Id, ext, val)                                                         \
                Dio_Set(Id##ext, val);
        /* macro to read the analog inputs */
        #define Adc_GetTYPEXMS(dest, com_msg, Id, ext)                                             \
                (dest) = Adc_Get(Id##ext);

        #define Adc_GetFIdTYPEXMS(Id, ext)                                                         \
                Adc_GetFId(Id##ext);

        #define Pwmout_SwitchOffFuncTYPEXMS(Id, ext)                                               \
                Pwmout_SwitchOffFunc(Id##ext);

        /* macro to control the digital outputs */
        #define Pwm_OutTYPEXMS(Id, ext, val, par)                                                  \
                Pwm_Out(Id##ext, val, &Id##par);

        /* macro to substitute the actuator value from the tester */
        #define ATS_UpdActrValTYPEXMS(val, Id, ext)                                                \
                ATS_UpdActrVal(val, Id##ext);

        /* macro to get the error status of the power stage */
        #define PwmOut_GetErrorInfoTYPEXMS(dest, com_msg_in, com_msg_out, Id, ext)                 \
                (dest) = PwmOut_GetErrorInfo(Id##ext);

        /* compares the sensor location and MSid */
        #define HESRV_COMPSENSLOCMSIDTYPEXMS(dest, Id, ext)                                        \
                (dest) = TRUE;

        #define HESRV_RXTYPEXMS(dest, Id, ext, com_msg, src_msg, CalcLoc)                          \
                (dest) = Id##src_msg;
#endif

/***** End of one-flow macros from DevLib *****/

#endif


#undef TYPEX

/* Undefine BX to prevent warnings if redefined */
#undef BX

#endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/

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

#define     HT2KTATS_ModId                /* module identifier */

/* Include Headerfiles                                                  */
/* ===================                                                  */

#include    PROJECT_H

#include    <pwm.h>
#include    "syc.h"
#include    <HT2KTATS.d>    /* DAMOS definitions and declarations:      */
                            /*  - definitions of local RAMs, exported   */
                            /*    RAMs and Application Parameters       */
                            /*  - declarations of imported RAMs and     */
                            /*    Application Parameters                */
/************************************************************************/
/*                     Module Internal Definitions                      */
/************************************************************************/
#ifndef SY_STERVK
    # error >>>> 'SY_STERVK' undefined !
#endif
/*****************************************************************************/

/* define-Constants */
/* ================ */

/* Macros local to this module */
/* =========================== */

/* Local Module RAM-Definitions (Attribute static) */
/* =============================================== */

/* Definition of variables only local to this module */
/* that is, not to be exported to other modules. */

static Pwmin_Result_t       ats_result;
#if (SY_STERVK > 0)
static Pwmin_Result_t       ats_result2;
#endif
/*****************************************                           */
/* ==================================                                */
/* Declaration (Prototypes) of Functions, which are only used in this module */

/*****************************************************************************/

/****************************************************************
 process: ht2ktats_Proc_Ini
 purpose:
 ****************************************************************/

 #define START_SECTION_Task_rProc_Ini
 #include "pragma.h"
 
 void    ht2ktats_Proc_Ini(void);
 
 void    ht2ktats_Proc_Ini(void)
 {
    /* initalisation of TPU is not necessary, because it is already done in the        */
    /* GPTA-initialisation function                                                    */

    SET_B_atsiok_msg;          /* information not available: ATS-Signal initialisation OK  */
    CLR_B_atstpuer_msg;        /* information not available: TPU error                     */
    CLR_B_atstpubsy_msg;       /* information not available: TPU busy                      */
    CLR_B_atstpustp_msg;       /* information not available: TPU stopped                   */
    CLR_B_atsumin_msg;         /* information not available: period duration below minimum */
    CLR_B_atsswerr_msg;        /* information not available: Software/configuration Error  */

    #if (SY_STERVK > 0)
    SET_B_ats2iok_msg;          /* information not available: ATS-Signal initialisation OK  */
    CLR_B_ats2tpuer_msg;        /* information not available: TPU error                     */
    CLR_B_ats2tpubsy_msg;       /* information not available: TPU busy                      */
    CLR_B_ats2tpustp_msg;       /* information not available: TPU stopped                   */
    CLR_B_ats2umin_msg;         /* information not available: period duration below minimum */
    CLR_B_ats2swerr_msg;        /* information not available: Software/configuration Error  */
    #endif


 }
 #define STOP_SECTION_Task_rProc_Ini
 #include "pragma.h"

/****************************************************************
 process: ht2ktats_Proc_ReIni
 purpose:
 ****************************************************************/
 #if (POSTDRV_SOFTRST_SY == 0)
 
 #define START_SECTION_Task_rProc_ReIni
 #include "pragma.h"
 
 void ht2ktats_Proc_ReIni(void);
  
 void ht2ktats_Proc_ReIni(void)
 {
  #if (POSTDRV_SOFTRST_SY == 0)
	ht2ktats_Proc_Ini();
  #endif	
 }
 
 #define STOP_SECTION_Task_rProc_ReIni
 #include "pragma.h"
 
 #endif
 
#define START_SECTION_Task_rProc_2ms
#include "pragma.h"

void ht2ktats_Proc_2ms(void);

void ht2ktats_Proc_2ms(void)
{
    sint16  temp_s16;
    uint32  temp_u32;
    sint16  dtaatsmn_tmp;

    uint8   atsstat;      /* state of the PWM */
    uint32  period_dur;   /* periode duration in GPTA ticks */
    uint32  high_dur;     /* high duration of signal in GPTA ticks */

	if (SyC_stSub != SYC_DRIVE)
	{
		return;
	}

    #if (SY_STERVK > 0)
    uint8   atsstat2;     /* state of the PWM */
    uint32  period_dur2;  /* periode duration in GPTA ticks */
    uint32  high_dur2;    /* high duration of signal in GPTA ticks */
    #endif

    dtaatsmn_tmp = KW_DTAATSMN;

    /* get PWM_input results */
    /* ********************* */
    Pwm_In(E_T_TAB1, (Pwmin_Result_t* const) &ats_result);

    atsstat    = ats_result.Pwmin_stSignal;
    period_dur = ats_result.Pwmin_tiPeriod;
    high_dur   = ats_result.Pwmin_tiHighdur;



    if(GETBIT_B(atsstat, PWMIN_NONEWPERIOD_POS))
    {
        /* ERROR: measurement is still running => no new data */
        CLR_B_atsval_msg;
        SET_B_atsinmsr_msg;
    }
    else
    {
        /* new data available */
        CLR_B_atsinmsr_msg;

        if(GETBIT_B(atsstat, PWMIN_TIMEROVERFLOW_POS))
        {
            /* ERROR: timer overflow */
            CLR_B_atsval_msg;
            SET_B_atsomax_msg;    /* if we have an timer overflow, we are also above max limit */
            SET_B_atsnoper_msg;

            tpats_msg    = tpsats_msg;
            taatsr_w = MAXWORD;
        }
        else
        {
            /* no error */
            SET_B_atsval_msg;
            CLR_B_atsomax_msg;
            CLR_B_atsnoper_msg;

            /*tpats_msg    = period_dur / GPTA_TICKS_PER_MS_U32 */
            temp_u32 = Pwmin_TicksToMs(period_dur);
            tpats_msg    = (uint8)SrvB_Min_U32(MAXBYTE, temp_u32);

            if(period_dur > high_dur)   /* result of division is smaller than MAXWORD */
            {                           /* period_dur > 0 => no division by zero possible */
                taatsr_w = (uint16)SrvB_Div64((((sint64) high_dur) << 16) , (sint32) period_dur  );
            }
            else
            {
                taatsr_w = MAXWORD;
            }
        }

    }

    PUT_B_atslevel_msg(GETBIT_B(atsstat, PWMIN_PINSTATE_POS));


    taats_w_old = taats_w_msg;        /* updation of old value */
    temp_s16 = sub_U16U16_S16( taatsr_w>>1 , taats_w_old>>1) ;

    if( dtaatsmn_tmp > MINWORD)  /* checking for positive KW */
    {
        if ( temp_s16  > (dtaatsmn_tmp>>1) )
        {
            temp_s16 = dtaatsmn_tmp ;
        }
        else if    (temp_s16 < -(dtaatsmn_tmp>>1) )
        {
            temp_s16 =  - (dtaatsmn_tmp) ;
        }
       else
        {
            temp_s16 = temp_s16<<1 ;
        }
    }
    else           /* if KW is negative */
    {
        if (temp_s16  < (dtaatsmn_tmp>>1))
        {
            temp_s16 = dtaatsmn_tmp ;
        }
        else if   (temp_s16 > -(dtaatsmn_tmp>>1))
        {
            temp_s16 = -(dtaatsmn_tmp) ;
        }
        else
        {
            temp_s16 = temp_s16<<1 ;
         }
    }

    taats_w_msg = add_U16S16_U16(taats_w_old, temp_s16 ) ;




#if (SY_STERVK > 0)

    Pwm_In(E_T_TAB2, (Pwmin_Result_t* const) &ats_result2);

    atsstat2    = ats_result2.Pwmin_stSignal;
    period_dur2 = ats_result2.Pwmin_tiPeriod;
    high_dur2   = ats_result2.Pwmin_tiHighdur;



    if(GETBIT_B(atsstat2, PWMIN_NONEWPERIOD_POS))
    {
        /* ERROR: measurement is still running => no new data */
        CLR_B_ats2val_msg;
        SET_B_ats2inmsr_msg;
    }
    else
    {
        /* new data available */
        CLR_B_ats2inmsr_msg;

        if(GETBIT_B(atsstat2, PWMIN_TIMEROVERFLOW_POS))
        {
            /* ERROR: timer overflow */
            CLR_B_ats2val_msg;
            SET_B_ats2omax_msg;    /* if we have an timer overflow, we are also above max limit */
            SET_B_ats2noper_msg;

            tpats2_msg    = tpsats_msg;
            taatsr2_w = MAXWORD;
        }
        else
        {

            /* no error */
            SET_B_ats2val_msg;
            CLR_B_ats2omax_msg;
            CLR_B_ats2noper_msg;


            /*tpats_msg    = period_dur / GPTA_TICKS_PER_MS_U32 */
            temp_u32 = Pwmin_TicksToMs(period_dur2);
            tpats2_msg   = (uint8)SrvB_Min_U32(MAXBYTE, temp_u32);

            if(period_dur2 > high_dur2) /* result of division is smaller than MAXWORD */
            {                           /* period_dur > 0 => no division by zero possible */
                taatsr2_w = (uint16)SrvB_Div64((((sint64) high_dur2) << 16) , (sint32) period_dur2  );
            }
            else
            {
                taatsr2_w = MAXWORD;
            }
        }

    }

    PUT_B_ats2level_msg(GETBIT_B(atsstat2, PWMIN_PINSTATE_POS));

    taats2_w_old = taats2_w_msg;        /* updation of old value */
    temp_s16 = sub_U16U16_S16( taatsr2_w>>1 , taats2_w_old>>1) ;

    if( KW_DTAATSMN > MINWORD)   /* checking for positive KW */
    {
        if ( temp_s16  > (KW_DTAATSMN>>1) )
        {
            temp_s16 = KW_DTAATSMN ;
        }
        else if    (temp_s16 < -(KW_DTAATSMN>>1) )
        {
            temp_s16 =  - (KW_DTAATSMN) ;
        }
       else
        {
            temp_s16 = temp_s16<<1 ;
        }
    }
    else           /* if KW is negative */
    {
        if (temp_s16  < (KW_DTAATSMN>>1))
        {
            temp_s16 = KW_DTAATSMN ;
        }
        else if   (temp_s16 > -(KW_DTAATSMN>>1))
        {
            temp_s16 = -(KW_DTAATSMN) ;
        }
        else
        {
            temp_s16 = temp_s16<<1 ;
         }
    }

    taats2_w_msg = add_U16S16_U16(taats2_w_old, temp_s16 ) ;



#endif
}

#define STOP_SECTION_Task_rProc_2ms
#include "pragma.h"

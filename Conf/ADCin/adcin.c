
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
 **************************************************************************
 </RBHead>*/

#define ADCin_ModId     /* module identifier */

/* Include Header files                                                   */
/* ====================                                                   */

#include PROJECT_H                  /* project specific header file       */
#include DFPMDEF_H                  /* methods of fault path management   */
#include <ADCIN.d>
                                    /* DAMOS definitions and declarations */

#include "adc.h"                    /* For ADCChannel defines             */
#include "Obs.h"
#include "rba_IoExtSmp480.h"
#include "syc_vld2lcy_pub.h"

/****************************************************************
processes declaration:
****************************************************************/

static inline void inl_adcin_1ms  (void)  __attribute__ ((always_inline));
static inline void inl_adcin_10ms (void)  __attribute__ ((always_inline));
void    adcin_ini2(void);
void    adcin_1ms(void);
void    adcin_10ms(void);
void    adcin_1msSwOff(void);
void    adcin_10msSwOff(void);

/****************************************************************
process: adcin inline 1ms
purpose: inline for 1ms adcin
****************************************************************/

static inline void inl_adcin_1ms(void)
{
    udkp1_w     = (uint16)Adc_Get(I_A_IP1);
    udkp2_w     = (uint16)Adc_Get(I_A_IP2);
    udkp1v_w    = udkp1_w;                      /* phys.: udkp1v_w = 4 * udkp1_w    */
    ulbkist_w   = (uint16)Adc_Get(E_A_LBK);     /* GGLBK                            */
    ukdsbks_w   = (uint16)Adc_Get(E_A_KND);
    udsvd_w     = (uint16)Adc_Get(E_A_LDF);
}

/****************************************************************
process: adcin inline 10ms
purpose: inline for 10ms adcin
****************************************************************/


static inline void inl_adcin_10ms(void)
{
    //udsu_w      = 1000; //now using SPI interface but not implemented yet, verify constant value to be correct until SMP480 works then change DSVCOMP_SY(uint16)Adc_Get(E_A_APS);     /* GGPU                 */

    wub_w      = (uint16)Adc_Get(BattURaw_I_A);   /* GGUBR                */
    udsbkv_w    = (uint16)Adc_Get(E_A_DSBKV);   /* GGBKV                */
}

/****************************************************************
process: adcin_ini2
purpose: initialisation of Ram
****************************************************************/

#define START_SECTION_Task_rini2
#include "pragma.h"
void adcin_ini2(void)
{
    inl_adcin_1ms();
    inl_adcin_10ms();
}
#define STOP_SECTION_Task_rini2
#include "pragma.h"

/****************************************************************
process: adcin_1ms process
purpose: copy the ADC result at start of 1ms raster
            (just after the ADC-conversion end)
****************************************************************/

#define START_SECTION_Task_r1ms
#include "pragma.h"
void    adcin_1ms(void)
{
    inl_adcin_1ms();
}
#define STOP_SECTION_Task_r1ms
#include "pragma.h"

/****************************************************************
process: adcin_10ms process
purpose: copy the ADC result at start of 10ms raster
****************************************************************/

#define START_SECTION_Task_r10ms
#include "pragma.h"
void    adcin_10ms(void)
{
    inl_adcin_10ms();
}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"

/****************************************************************
process: adcin_1msSwOff process
purpose: copy the ADC result at start of 1ms raster
            (just after the ADC-conversion end)
****************************************************************/

#define START_SECTION_Task_r1msSwOff
#include "pragma.h"
void    adcin_1msSwOff(void)
{
if(SyC_stSub == SYC_POSTDRIVE)
    inl_adcin_1ms();
else return;
}
#define STOP_SECTION_Task_r1msSwOff
#include "pragma.h"

/****************************************************************
process: adcin_10msSwOff process
purpose: copy the ADC result at start of 10ms raster
****************************************************************/

#define START_SECTION_Task_r10msSwOff
#include "pragma.h"
void    adcin_10msSwOff(void)
{
    if(SyC_stSub == SYC_POSTDRIVE)
    inl_adcin_10ms();
else return;
}
#define STOP_SECTION_Task_r10msSwOff
#include "pragma.h"
/*{processes...}*/

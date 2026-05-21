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
#define     APP2SV_ModId                          /* module identifier  */

/* Include Headerfiles                                                             */
/* ===================                                                             */

#include    PROJECT_H       /* project specific header file (defined in MAKE-file) */






#include    <app2sv.d>      /* DAMOS definitions and declarations:                 */
                            /*  - definitions of local RAMs, exported              */
                            /*    RAMs and Application Parameters                  */
                            /*  - definitions of date                              */
                            /*  - declarations of imported RAMs and                */
                            /*    Application Parameters                           */

/* ******************************************************************************* */
/*                             Module Internal Definitions                         */
/* ******************************************************************************* */

/* Define-Constants                                                                */
/* ================                                                                */

/* #define         <constant>              <value>   */

#ifndef SY_SGANZ
  #error '>>>> SY_SGANZ undefined!'
#endif

/* Macros Local To This Module                                                     */
/* ===========================                                                     */

/* #define         <macro>                 <meaning> */

 /* Local Prototypes (attribute static)                                             */
/* ===================================                                             */
/* Declarations (Prototypes) of functions, only used in this module                */

/* static  <data type>             <name>  (<data type> <parameter>,...); */
static void app2sv_calculate(void);


/************************************************************************/
/*                Process Declaration                                   */
/************************************************************************/
void app2sv_Proc(void);

#if ((POSTDRV_SOFTRST_SY == 0))
void app2sv_Proc_ReIni(void);
#endif

 /*
**  FUNKTIONSBESCHREIBUNG:
**  ----------------------
**
** In dieser Funktion werden die Rohwerte der Fahrpedalsensoren gesammelt und
** in ein spezielles Array gelgt, damit das OBD-Scantool darauf zugreifen kann.
** Diese Werte mssen im Mode 1 (Ist-Werte) und im Mode 2 (Fehlerumgebungsdaten)
** in einem vorgegebenen Format bereitgestellt werden.
**
** Dazu werden die Rohwerte von 10 auf 8 Bit umquantisiert.
**
*/

/****************************************************************
process: _200ms
purpose:
****************************************************************/

#define START_SECTION_Task_rProc_200ms
#include "pragma.h"
static void app2sv_calculate(void)
{
	uint8 temp1_u8, temp2_u8;
	uint16 _t1uint16, temp1_u16, temp2_u16;
	sint16 _t1sint16;

#if (SY_SGANZ > 1)
uint16 temp_upwg1_cw, temp_upwg2_cw;
#if (MDG1MSGCNCPT_SC > 0)
temp_upwg1_cw = upwg1_cw_msg;
temp_upwg2_cw = upwg2_cw_msg;
if (!(GET_B_masterhw_msg))
#else
temp_upwg1_cw = upwg1_cw;
temp_upwg2_cw = upwg2_cw;
if (!(GET_B_masterhw))
#endif
    /* values for Slave-ECU */
    {
		temp1_u16 = ((temp_upwg1_cw) >> 2);
        temp1_u8 = (uint8)((temp1_u16 > 255) ? (255) : (temp1_u16));       

        if (GETBIT_B(KW_CWAPP2SV,0))
        {
            temp2_u16 = ((temp_upwg2_cw) >> 1);   
			temp2_u8 = (uint8)((temp2_u16 > 255) ? (255) : (temp2_u16)); 
        }
        else
        {
            temp2_u16 = ((temp_upwg2_cw) >> 2);   
			temp2_u8 = (uint8)((temp2_u16 > 255) ? (255) : (temp2_u16)); 
        }
    }
    else
#endif
    /* values for Single- or Master-ECU */
    {
		
		_t1sint16 = SrvB_Div16((SrvB_Mul32(APP_uRaw1unLim, 128)),3125);
		/* limit code */
		_t1uint16 = (uint16)(SrvB_RangeLimiter_S16(_t1sint16, (sint16)0, MAXINT16));
		/* min=0, max=65535 */
		
		temp1_u16 = (_t1uint16 >> 2);       
		temp1_u8 = (uint8)((temp1_u16 > 255) ? (255) : (temp1_u16)); 		
		
		_t1sint16 = SrvB_Div16((SrvB_Mul32(APP_uRaw2unLimWoNTP, 128)),3125);
		/* limit code */
		_t1uint16 = (uint16)(SrvB_RangeLimiter_S16(_t1sint16, (sint16)0, MAXINT16));
		/* min=0, max=65535 */

		if (GETBIT_B(KW_CWAPP2SV,0))
        	{
	            temp2_u16 = (_t1uint16 >> 1);  
				temp2_u8 = (uint8)((temp2_u16 > 255) ? (255) : (temp2_u16)); 				
		/* Function development: A limitation is not wanted by customer. */
	        }
	        else
	        {
				temp2_u16 = (_t1uint16 >> 2);    
				temp2_u8 = (uint8)((temp2_u16 > 255) ? (255) : (temp2_u16)); 				
	        }
    }
    
    /* Pedal-Sollwert 1 (PID 0x49) 
       Quantisierung: 1 Ink == 0,0098V    
    */
    
	s1fl2p49 = temp1_u8;
	s1fl2p49_msg = temp1_u8;

    /* 
    Pedal-Sollwert 2 (PID 0x4A) 
    Quantisierung: 1 Ink == 0,0098V (CWAPP2SV.0 = 1)
                   1 Ink == 0,0195V (CWAPP2SV.0 = 0)
    */

	s1fl2p4a = temp2_u8;
	s1fl2p4a_msg = temp2_u8;

}
#define STOP_SECTION_Task_rProc_200ms
#include "pragma.h"


/****************************************************************
process: app2sv_Proc
purpose:
****************************************************************/

#define START_SECTION_Task_rProc_200ms
#include "pragma.h"

void app2sv_Proc(void)
{
    app2sv_calculate();
}

#define STOP_SECTION_Task_rProc_200ms
#include "pragma.h"

#if ((POSTDRV_SOFTRST_SY == 0))

#define START_SECTION_Task_rProc_ReIni
#include "pragma.h"

void app2sv_Proc_ReIni(void)
{
  /* Proc_Reini: sequence call #1  */

  /* If-block: sequence call #1/Then #1  */
    (s1fl2p49= (uint8)0);
    (s1fl2p49_msg = (uint8)0);
  /* If-block: sequence call #1/Then #2  */
    (s1fl2p4a = (uint8)0);
    (s1fl2p4a_msg = (uint8)0);
}

#define STOP_SECTION_Task_rProc_ReIni
#include "pragma.h"

#endif


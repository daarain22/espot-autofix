/* EasyCASE V6.5 31.03.2006 08:56:49 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,80,4,-11,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Courier New,,100,4,-166,0,400,0,0,0,0,0,0,3,2,1,49,1200,1200
LastLevelId=14 */
/* EasyCASE ( 1
   MoCSOP_Co_pub.h */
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
#ifndef _MOCSOP_CO_PUB_H                                           /* protect multiple includes */
#define _MOCSOP_CO_PUB_H
/* EasyCASE - */
/*
***************************************************************************************************
* defines
***************************************************************************************************
*/

/* Bit access masks for Messages */

/*
 * values representing the bit-position for the injection valve diagnosis
 */
#define MOCSOP_NOTOK_BP       0  /* PS Result: diagnosis result not ok */
#define MOCSOP_NOTDESERR_BP   1  /* PS Result: not desired error       */
#define MOCSOP_INJPRFM_BP     2  /* PS Result: injection performed     */
#define MOCSOP_INJRSLTRDY_BP  3  /* PS Result: result ready            */
#define MOCSOP_HWRDY_BP       4  /* PS Result: Hardware NOT ready, e.g.    */
                                 /*            CRS-PV buffer NOT loaded    */

/*
 * masks for evaluating representing the bitnumber for the injection valve diagnosis
 */
#define MOCSOP_VALID_MSK     0x1F                       /* Mask to get valid result bits */
#define MOCSOP_NOTOK_MSK      (1 << MOCSOP_NOTOK_BP)     /* Bit = 1 means no valid result      */
#define MOCSOP_NOTDESERR_MSK  (1 << MOCSOP_NOTDESERR_BP) /* Bit = 1 means not desired error    */
#define MOCSOP_INJPRFM_MSK    (1 << MOCSOP_INJPRFM_BP)   /* Bit = 1 means injection performed  */
#define MOCSOP_INJRSLTRDY_MSK (1 << MOCSOP_INJRSLTRDY_BP)/* Bit = 1 means result ready         */
#define MOCSOP_HWRDY_MSK      (1 << MOCSOP_HWRDY_BP)     /* Bit = 1 means Hardware NOT ready (inverse logic)*/

/*
 * values representing the bit-position for the injection valve diagnosis
 * keep the old values due to compatibility
 */
#define MOCSOP_DIAGNOSISNOTOK_BP       MOCSOP_NOTOK_BP     /* PS Result: diagnosis result not ok */
#define MOCSOP_RESULTSHORTCUTUBATT_BP  MOCSOP_NOTDESERR_BP /* PS Result: not desired error       */
#define MOCSOP_RESULTCURRENTSENSED_BP  MOCSOP_INJPRFM_BP   /* PS Result: injection performed     */
#define MOCSOP_RESULTREADY_BP          MOCSOP_INJRSLTRDY_BP   /* PS Result: result ready            */

/*
 * masks for evaluating representing the bitnumber for the injection valve diagnosis
 * keep the old values due to compatibility
 */
#define MOCSOP_NOT_OK        MOCSOP_NOTOK_MSK      /* Bit = 1; no valid result     */
#define MOCSOP_SC_UBATT      MOCSOP_NOTDESERR_MSK  /* Bit = 1; not desired error   */
#define MOCSOP_CURRENT_SENS  MOCSOP_INJPRFM_MSK    /* Bit = 1; injection performed */
#define MOCSOP_RESULT_RDY    MOCSOP_INJRSLTRDY_MSK /* Bit = 1; result ready        */

// old
/* #define DVE_ENDSTUFE_FREIGEBEN  AS_dimdk_NOW(PORT_ACTIVE); */
/* #define DVE_ENDSTUFE_SPERREN    AS_dimdk_NOW(PORT_INACTIVE); */
// new
#define DVE_ENABLE_PS             //Dio_Set(P_DVEDIS, DVE_POWER_STAGE_ON); only GS/* means DVE power stage ON  */
#define DVE_DISABLE_PS            //Dio_Set(P_DVEDIS, DVE_POWER_STAGE_OFF); only GS/* means DVE power stage OFF */
#define DVE_POWER_STAGE_OFF      1
#define DVE_POWER_STAGE_ON       0

/* defines for switching on/off the good test (for MoCSOP_swtPsvTst_C) */
#define MOCSOP_PSVTST_ON  1
#define MOCSOP_PSVTST_OFF 0


/*************** New interface with InjVlv() ************************/

/* defines for the new interface with InjVlv() -function parameter- */
/* bit position */
#define MOCSOP_PSVTST_BP 0
/* masks for evaluating */
#define MOCSOP_PSVTST_MSK (1 << MOCSOP_PSVTST_BP)   /* 1: positive test request, 0: negative test request */

/* defines for the new interface with InjVlv() -return value- */
/* bit position */
#define MOCSOP_RSLTRDY_BP      0
#define MOCSOP_SUCCESS_BP      1
#define MOCSOP_NOSOPTSTPSBL_BP 2

/* masks for evaluating */
#define MOCSOP_RSLTRDY_MSK       (1 << MOCSOP_RSLTRDY_BP)      /* 1: Result ready, 0: wait for result    */
#define MOCSOP_SUCCESS_MSK       (1 << MOCSOP_SUCCESS_BP)      /* Test successful (1:YES, 0:NO)          */
#define MOCSOP_NOSOPTSTPSBL_MSK  (1 << MOCSOP_NOSOPTSTPSBL_BP) /* 1: Test not possible, 0:Test possible) */

#define MOCSOP_ERR_MSK 0xFFFF0000                   /* Mask for reporting error type or cause */

/* EasyCASE - */
/* EasyCASE < */
/*
***************************************************************************************************
* type defs and enums
***************************************************************************************************
*/
/* type-definitions for testing the injection valve for DS */
typedef enum
{
    MOCSOP_INI_E,    /* Start shutoff path test */
    MOCSOP_DIA_E     /* request diagnosis form power stage */
} MoCSOP_PSTst_t;
/* EasyCASE > */
/* EasyCASE - */
#endif /* _MOCSOP_CO_PUB_H */
/* EasyCASE ) */

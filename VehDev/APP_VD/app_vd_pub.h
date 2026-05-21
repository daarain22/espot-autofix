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


#ifndef _APP_VD_PUB_H
#define _APP_VD_PUB_H


/* define values for fault check of raw sensor signals */
#define  APP_SRCHIGHOK     0
#define  APP_SRCHIGHDEF   15
#define  APP_SRCLOWOK      0
#define  APP_SRCLOWDEF    15

/* define values for fault check of signalplausibility */
#define  APP_PLASIGOK      0
#define  APP_PLASIGDEF    15

/* define values for signal quality of raw sensor signals */
#define  APP_RAWSIGOK          0
#define  APP_RAWSIGPRELIMDEF   3
#define  APP_RAWSIGFINALDEF   15

/* define values for signal quality of APP signal */
#define  APP_SIGOK                0
#define  APP_SNGLSIGPRELIMDEF     5
#define  APP_DBLSIGPRELIMDEF      6
#define  APP_FINALLIMP            7
#define  APP_LIMPPRELIMDEF        9
#define  APP_DBLSIGDEF           12
#define  APP_PLAUSBRKDEF         14

/* define values for signal quality flag of APP signal */
#define  APP_ALLOK                0
#define  APP_QUALINIT             1
#define  APP_SNGLSNSRDEF          2
#define  APP_SIGDSBLD             3
#define  APP_DBLSNSRDEF           4


/* define bitpositions for signal source */
#define  APP1_BP      0
#define  APP2_BP      1
#define  APPDEF_BP    2
#define  APPLIMP_BP   3
#define  APPNORM_BP   6

/* define for APP_swtHiImpdEna_C */
#define  APP_HIIMPDENA 0
#define  APP_PLUGDROP  1

/* define values for signal quality for High Impedance Defect Detection */
#define  APP_HIIMPDDETOK         0
#define  APP_HIIMPDDETTEMPDEF    3
#define  APP_HIIMPDDETFINALDEF   15

/* define values for signal quality for drift diagnosis */
#define  APP_DIADRFTOK         0
#define  APP_DIADRFTTEMPDEF    3
#define  APP_DIADRFTFINALDEF   15


#define APP_DIADRFT_OFF             0    /* APP Drift diagonastics completed or deactivated     */
#define APP_DIADRFT_ON              1    /* APP Drift diagonastics ON                           */
#define APP_DIADRFT_WRITE_EEPROM    2    /* APP Drift diagonastics complete                     */
#define APP_ERROR_COND             1    /* APP Drift Error condition true                       */
#define APP_OK_COND                2    /* APP Drift Ok condition true                          */
#define APP_OK_COND_ERROR_COND     3    /* APP Drift Error condition true,Ok condition also true*/


#define APP_FORMTXTTAB             37   /* Formularue for text display */
#define APP_NORMTAB1               0    /* Normal value for table0 */
#define APP_BETATIGEN              74   /* Display text "Betatigen" on tester */
#define APP_ADPLAUFT               1    /* Display text "ADP Lauft" on tester */
#define APP_ADPIO                  2    /* Display text "ADP i.o." on tester */
#define APP_ERROR                  90   /* Display text "Error" on tester */
#define APP_DEFAULT                0


/* define values for SENT APP signal */
#define  APP_SENTCNTRDEF          15
#define  APP_SENTCNTROK     	  0
#define  APP_SENTCRCDEF      	  15
#define  APP_SENTCRCOK            0
#define  APP_SENTINVDEF        	  15
#define  APP_SENTINVOK            0
#define  APP_SENTSIGDEF           15
#define  APP_SENTSIGOK         	  0


/*
***************************************************************************************************
* type defs and enums
***************************************************************************************************
*/
/* Enum used for Status of kickdown learn */
enum
{
    KDLRN_INIT,
    KDLRN_NOTSTARTED,
    KDLRN_STARTED,
    KDLRN_INPROGRESS,
    KDLRN_STORE,
    KDLRN_ERROR,
    KDLRN_FINISHED
};

/*
***************************************************************************************************
* Prototypes
***************************************************************************************************
*/

void APP_VD_Proc_Ini(void);
void APP_VD_Proc(void);
void APP_VD_DSM_Clear(void);
#if (APP_NOIFLT_SY != 0)
void APP_DD1Read(void);
void APP_DD2Read(void);
#endif

#if ( KDLRNREADENA_SC == 1 )
uint8  APP_sndInfoTip(uint8 cmd);
uint32 APP_getInfoStatus(uint8 cmd);
#endif
#endif /* _APP_VD_PUB_H */

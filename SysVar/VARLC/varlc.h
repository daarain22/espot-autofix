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
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $generated_:$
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

#ifndef     VARLC_H_ModId
#define     VARLC_H_ModId                /* module identifier */


/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
/*{system_constant_check...}*/

/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */

/* definitions for code combinations */
#define MANDATORY 0
#define COND1     1
#define COND2     2
#define COND1_CELLNO(X)      	Codecombination[X][COND1].byt.h
#define COND1_VAL(X)			Codecombination[X][COND1].byt.l
#define COND2_CELLNO(X)      	Codecombination[X][COND2].byt.h
#define COND2_VAL(X)			Codecombination[X][COND2].byt.l
#define MANDATORY_CELLNO(X)		Codecombination[X][MANDATORY].byt.h
#define MANDATORY_VAL(X) 		Codecombination[X][MANDATORY].byt.l
/* indices of code cells */
typedef enum
{
MARKE_CC,
FREI0_CC,
LENKER_CC,
V8HDZ_0_CC,
FZGKL_CC,
FZGTYP_CC,
FREI1_CC,
ABSMKT_CC,
ABGVAR_CC,
DADRKR_CC,
PARFIL_CC,
KRAQU_CC,
GEART_CC,
GANGST_CC,
VONAGE_CC,
FREI3_CC,
ASRESP_CC,
CAN_CC,
KLIMA_CC,
FRQTRO_CC,
STDHZG_CC,
AC4C_CC,
STRSTP_CC,
V8HDZ_1_CC,
GRAADR_CC,
NIVEAU_CC,
ANHSTG_CC,
KRAST_CC,
QSP_CC,
VEHPARK_CC,
LUETAK_CC,
ELUEF_CC,
ELZWP_CC,
NO_OF_CELLS    /* must be last entry */
}CC_INDICES_T;

/* indices of vk* variables */
typedef enum
{
MARKE_VK,
MARKE2_VK,
FZGTYP_VK,
FZGTYP2_VK,
FZGTYP3_VK,
FZGTYP4_VK,
FZGTYP5_VK,
ABSMKT_VK,
ABSMKT2_VK,
ABGVAR_VK,
ABGVAR2_VK,
DADRKR_VK,
PARFIL_VK,
KRAQU_VK,
GEART1_VK,
GEART2_VK,
PEDCH_VK,
GEART3_VK,
GEART4_VK,
GEART5_VK,
GEART6_VK,
GEART7_VK,
GEART8_VK,
GANGST_VK,
VONAGE_VK,
ASRESP_VK,
CAN_VK,
KLIMA_VK,
FRQTRO_VK,
ADR_VK,
NIVEAU_VK,
ANHSTG_VK,
KRAST_VK,
LUETAK_VK,
ELUEF_VK,
ELZWP_VK,
QSP_VK,
VEHPARK_VK,
STRSTP_VK,
NO_OF_VK_VAR 	 /* must be last entry */
}VK_INDICES_T;

/* MONITORING */
/* the following data is needed by %DVARLC to calculate the checksums for */
/* the monitoring functions                                               */
/* MONITORED_VK : index of monitored vk-variable (defined in varlc.h)     */
/* vk_monitored : pointer to vk-variable		 (defined in varlc.c)     */
#define MONITORED_VK	PEDCH_VK
#define ANZ_VARTABC 142
/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

/*{macro_definition...}*/

/* Exported RAM-Definitions                                             */
/* ========================                                             */
typedef struct
{
	Byte	TabCellNo;		/* code cell number		  */
	Byte	TabVkNo;		/* vk number              */
	Byte	TabCellVal;		/* value of code cell     */
	Byte	TabCriteria;	/* value for vk*-variable */
} T_vartabc;
typedef struct
{
	uint8 Attr;
	const volatile uint8* MatrData;
	uint8 MatrLen;
} T_CodeMatrix;

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */

/*{global_ram_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_ram_definition...}*/

/* Global Prototypes                                                    */
/* =================                                                    */

/* Declarations (Prototypes) of functions                               */
void VARLC_writeLCodWrdIntoArray(const volatile uint8*, uint8*);
void VARLC_set_vk_variables(const uint8*);
void VARLC_set_LoginLabels(const uint8*);
void VARLC_writeAttribBytIntoArray(T_CodeMatrix *);
/*{global_function_prototype...}*/

/* Inline Functions                                                     */
/* ================                                                     */

/* Declarations of inline functions                                     */

/*{inline_function...}*/

#endif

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


#define     DVARLC_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include   DFPMDEF_H       /* methods of fault path management          */

#include   "varlc.h"
#include   "dvarlc.h"
#include   "eep.h"	        /* EEPROM specific header file              */
#include   "dfes_dia_pub.h" /* fault code memory specific header        */


#include   <DVARLC.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */


/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

#ifndef SY_VARTEST
	# error >>>> 'SY_VARTEST' undefined !
#endif

#ifndef SY_VARL
	# error >>>> 'SY_VARL' undefined !
#endif



/* definitions for EEPROM */
#define EEP_ORDSTAT_I_IDLE 0x0

/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */
/*{macro_definition...}*/

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */

#if (SY_VARL > 0)


extern const T_vartabc VARTABC[];

#if ( SY_VARTEST == 0)
	static  Eep_Diag_Data_t 	eepromBuffer;	/* ram structur like eeprom page for write order */
	static  uint8		        eepReadOrder;
#endif


/*{static_ram_definition...}*/

/*{static_bitstruktur_definition...}*/

/* Local Prototypes (attribute static)                                  */
/* ===================================                                  */

INLINE_FUNCTION void prepare_monitoring(uint16, const volatile uint8*);

INLINE_FUNCTION bool IsValInMatrix(uint8, T_CodeMatrix);

static bool checkCodMatrix(const uint8*);
static uint8 check_CK_double(const uint8*);
static uint8 check_CK_triple(const uint8*);
static bool check_vartabc(const uint8*);
static bool set_vk_by_vartabc(const volatile uint8*);
#if (SY_VARTEST == 1)
static bool setVarCriteria(const uint8*);
#endif


/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/

/* Exported RAM-Definitions                                             */
/* ========================                                             */

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */

/*{data_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */
extern const uint8* vk_monitored;
/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_data_definition...}*/
/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/

#define START_SECTION_Task_rini
#include "pragma.h"
void    dvarlc_ini(void)
{
	uint8 tLaCodWo[8];
	SfpType	sfpTempVAR;

    #if (SY_VARTEST == 1)
    uint8 i;
    #endif

	sfpTempVAR  = getSfp(DFP_VAR);

	lcfailchk  = 0xFF;	 /* means no fault */
	lcfailcell = 0xFF;

#if ( SY_VARTEST == 0)

	/************ S E R I E   M O D E **************/
	SET_B_varserie;

	/* The parameter code is read from the EEPROM-mirror in tLaCodWo */
	Eep_ReadRam(EEP_DIAG_DATA_VARCODELONG_AU8, tLaCodWo);
    /* MISRA rule 86: "Eep_ReadRam returns a value which is not being used" violated intentionally */

	/* Case 1:  if the long code word is valid and matches the entries of the VARTABC-table	*/
	/*			then the vk-variables are set												*/
	if (!set_vk_by_vartabc(tLaCodWo))
	{
		/* Case 2:	if the long code word causes an error try the VARLDEF */
		if (set_vk_by_vartabc( &KWB_VARLDEF(0) ))
		{
			if((tLaCodWo[0] != 0) || (tLaCodWo[1] != 0) || (tLaCodWo[2] != 0) || (tLaCodWo[3] != 0) ||
			   (tLaCodWo[4] != 0) || (tLaCodWo[5] != 0) || (tLaCodWo[6] != 0) || (tLaCodWo[7] != 0)   )
			{
				/* long code word is not OK and no EEPROM bit flipping */
                Eep_WriteRam(EEP_DIAG_DATA_VARCODELONG_AU8, (uint8*) &KWB_VARLDEF(0));
                /* MISRA rule 86: "Eep_ReadRam returns a value which is not being used" violated intentionally */
                /* MISRA rule 45: "Dangerous pointer cast results in loss of const qualification" cannot be avoided */
                /* MISRA rule 45: "Dangerous pointer cast results in loss of volatile qualification" cannot be avoided */ 
			}
		}
		else
		{
			/* F A T A L   E R R O R:	 */
			/* no valid code word found  */
			SET_B_varnpl;					/* causes irreversible fuel cutoff */
			setErfNpl(sfpTempVAR);			/* set error flag */
		}
	}
	setSfpZyf(sfpTempVAR);   		/* set cycle flag */

#elif ( SY_VARTEST == 1)

	/************ A P P L I C A T I O N   M O D E **************/
	CLR_B_varserie;

	/* Check if ECU is with ETK */
	B_etk = dr_etk_IsETK();

	if (GET_B_etk)
	{
		/* The parameter code is saved from CODE_VAR in tLaCodWo */
		for(i=0;i<8;i++)
		{
			tLaCodWo[i] = KWB_CODE_VAR(i);
		}
	}

	/* Case 1:  if the long code word is valid and matches the entries of the VARTABC-table	*/
	/*			then the vk-variables are set												*/
	if (!setVarCriteria(tLaCodWo))
	{
		/* Case 2:	if the long code word causes an error try the VARLDEF */
		if (!set_vk_by_vartabc( &KWB_VARLDEF(0) ))
		{
			/* F A T A L   E R R O R:	 */
			/* no valid code word found  */
			SET_B_varnpl;					/* causes irreversible fuel cutoff */
			setErfNpl(sfpTempVAR);			/* set error flag */
		}
	}
	setSfpZyf(sfpTempVAR);   		/* set cycle flag */
#else
	# error >>>> the value of 'SY_VARTEST' is not defined !
#endif
	repSfp(DFP_VAR,sfpTempVAR);
}
#define STOP_SECTION_Task_rini
#include "pragma.h"





#define START_SECTION_Task_r100ms
#include "pragma.h"
void	dvarlc_100ms(void)
{
	SfpType	sfpTempVAR;
#if ( SY_VARTEST == 0)
	Eep_Diag_Data_t 	mirrorBuffer;
#endif

	sfpTempVAR  = getSfp(DFP_VAR);

#if ( SY_VARTEST == 0)
	/************ S E R I E   M O D E **************/
	SET_B_varserie;	  /*serie mode*/

	/* normally the code is executed every 200ms           */
	/* if an error occurs the code is executed every 100ms */
	if(GET_B_r200ms || (eepReadOrder != EEP_ORDSTAT_I_IDLE) || (varnplctr > 0))
	{
		if (varnplctr >= KW_AVARNPL)
		{
			SET_B_varnpl;

   	     	setSfpZyf(sfpTempVAR);   		/* set cycle flag */
   			setErfNpl(sfpTempVAR);
		}
		else
		{
			if(eepReadOrder != EEP_ORDSTAT_I_IDLE)
			{
				/* reading from EEPROM has not finished yet */
				switch(eepReadOrder)
				{
					case EEP_ORDSTAT_I_SUCCEEDED:
						/* reading from EEPROM was successful    */
						/* -> write the data to the EEPROM-mirror */
						Eep_WriteRam(EEP_DIAG_DATA, (uint8 *) &eepromBuffer);
                        /* MISRA rule 86: "Eep_ReadRam returns a value which is not being used" violated intentionally */
                        /* MISRA rule 45: "Casting to different object pointer type" cannot be avoided */
						eepReadOrder = EEP_ORDSTAT_I_IDLE;
						break;

					case EEP_ORDSTAT_E_ABORTED:
						/* error while reading EEPROM */
						varnplctr++;
						eepReadOrder = EEP_ORDSTAT_I_IDLE;
						break;

					default:
						/* transaction lasts more than 100ms */
						varnplctr++;
                        break;
				}
			} /* eepReadOrder.status != EEP_IDLE */

			if(eepReadOrder == EEP_ORDSTAT_I_IDLE)
			{
			 	/* read of the TESTER-page in EEPROM-Mirror */
				if (Eep_ReadRam(EEP_DIAG_DATA, (uint8 *) &mirrorBuffer) != EEP_READRAM_E_WRG_CHKSUM)
				/* MISRA rule 45: "Casting to different object pointer type" cannot be avoided */
				{
					/* checksum OK */
					/* check whether long code word in EEPROM-mirror is in VARTABC  */
					/* and calculate the variant criteria							*/
					if (set_vk_by_vartabc(mirrorBuffer.VarCodeLong_au8))
					{
						/* if found, then refresh vk*-rams and login-labels*/
						clrErfTyp(sfpTempVAR);			/* clear error-flag */
				        setSfpZyf(sfpTempVAR);   		/* set cycle flag */

						varnplctr = MINBYTE;
					}
					else
					{	/* parameter code from EE-mirror not found in VARTABC */
						varnplctr++;
					}
				}
				else
				{
					/* checksum not OK -> restore EEPROM-mirror by EEPROM */
					/* copy the TESTER-page of the EEPROM in eepromBuffer */
					if(Eep_Read(EEP_DIAG_DATA, (uint8 *) &eepromBuffer, &eepReadOrder) != EEP_READ_I_ACCEPTED)
					/* MISRA rule 45: "Casting to different object pointer type" cannot be avoided */
					{
						/* reading of EEPROM is not accepted and will not be processed */
						eepReadOrder = EEP_ORDSTAT_I_IDLE;
					}
					varnplctr++;
				}
			} /* eepReadOrder.status == EEP_IDLE */
		} /* varnplctr >= KW_AVARNPL */

		CLR_B_r200ms;
	}
	else
	{
		SET_B_r200ms;
	}

#elif ( SY_VARTEST == 1)
	/************ A P P L I C A T I O N   M O D E **************/
    CLR_B_varserie;
	if(GET_B_r200ms)
	{
		/* this is done every 200ms */
		B_etk = dr_etk_IsETK();						/* ECU with ETK? */

		if (GET_B_etk)
		{
			/* check if the code word is valid						 			 */
			if (!setVarCriteria((uint8*) CODE_VAR))
			{
				/* code word is not valid -> try Renner variant (VARLDEF)                */
				if (!set_vk_by_vartabc( &KWB_VARLDEF(0) ))
				{
					/* Renner variant is also invalid -> fatal error */
					SET_B_varnpl;					/* causes irreversible fuel cutoff */
					setErfNpl(sfpTempVAR);			/* set error flag */
				}
			}
			setSfpZyf(sfpTempVAR);   		/* set cycle flag */
		}

		CLR_B_r200ms;
	}
	else
	{
		SET_B_r200ms;
	}

#else
	# error >>>> the value of 'SY_VARTEST' is not defined !
#endif
	repSfp(DFP_VAR,sfpTempVAR);
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"


/****************************************************************
process: prepare_monitoring
purpose: determinates the variables which are needed by the
		 monitoring functions
input:	 uint16* used_lines: pointer to array containing the lines in vartabc, which are
							 used to determinate the vk*-variables
		 uint8* CodeCells  : pointer to array containing values of codecells
		 uint8* vkArray    : pointer to array containing values of vk*-variables
output:	 none
****************************************************************/
INLINE_FUNCTION void prepare_monitoring(uint16 used_line, const volatile uint8* LCW)
{
	csvklcw_w = (uint16)    LCW[0] + LCW[1] + LCW[2] + LCW[3] + LCW[4] + LCW[5] + LCW[6] + LCW[7] +
				            VARTABC[used_line].TabCellNo      + VARTABC[used_line].TabVkNo        +
				            VARTABC[used_line].TabCellVal     + (*vk_monitored);
}


/****************************************************************
process: IsValInMatrix
purpose: called from checkCodMatrix
		 looks up, whether the value is in the code matrix
input:	 uint8 value: value after which is searched
		 T_CodeMatrix MatrArray: code matrix which is searched
output:	 TRUE: value found FALSE: value not found
****************************************************************/
INLINE_FUNCTION bool IsValInMatrix(uint8 value, T_CodeMatrix MatrArray)
{
	uint8 i;
	for(i=0; i<MatrArray.MatrLen; i++)
	{
		if(value == MatrArray.MatrData[i] )
		{
			return TRUE; /* value found in matrix */
		}
	}
	return FALSE; /* value not found in matrix */
    /* MISRA rule 82: "IsValInMatrix() has more than one 'return' path" violated intentionally */
}

/****************************************************************
process: checkCodMatrix
purpose: checks every code cell against its code matrix and attribute byte
input:	 uint8* CodeCells: array containing all code cells
							(long code word splitted into its cells)
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
static bool checkCodMatrix(const uint8 *CodeCells)
{
	uint8 i;

	T_CodeMatrix MatrArray[NO_OF_CELLS];
	uint8 defaultValues[NO_OF_CELLS];

	VARLC_writeLCodWrdIntoArray( &KWB_VARLDEF(0), defaultValues);

	VARLC_writeAttribBytIntoArray(MatrArray);	           /* copy attribute bytes and matrices into an array */

	for(i=0; i < NO_OF_CELLS; i++)
	{
		if(GETBIT_B(MatrArray[i].Attr, 5))
		{
			if(CodeCells[i] != defaultValues[i])	/* value must not be changed, so it has to*/
			{										/* be the same as the default value (VARLDEF) */
				lcfailchk  = 1;
				lcfailcell = i;
				return FALSE;	/* error: code cell must not be changed */
			}
		}
		else
		{
			if(!GETBIT_B(MatrArray[i].Attr, 2)) /* if bit2=true -> all values possible -> no error can occur */
			{
				if(IsValInMatrix(CodeCells[i], MatrArray[i]))
				{
					/* value of tester cell is in matrix */
					if(GETBIT_B(MatrArray[i].Attr, 4))
					{
						lcfailchk  = 1;
						lcfailcell = i;
						return FALSE; /* value must NOT be in code matrix */
					}
				}
				else
				{
					/* value of tester is not in matrix */
					if(GETBIT_B(MatrArray[i].Attr, 3))
					{
						lcfailchk  = 1;
						lcfailcell = i;
						return FALSE; /* value MUST be in code matrix */
					}
				}
			}
		}
	}
	lcfailchk  = 0xFF;
	lcfailcell = 0xFF;
	return TRUE; /* no error found */
    /* MISRA rule 82: "checkCodMatrix() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"


/****************************************************************
process: DVARLC_checkAttribBit1
purpose: checks if security access is necessary 
input:	 uint8* LCW: array containing long code word
output:	 TRUE: security access necessary FALSE: security access not necessary
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
bool    DVARLC_checkAttribBit1(const uint8* LCW)
{
	uint8 i;
	T_CodeMatrix MatrArray[NO_OF_CELLS];
	uint8 desiredValues[NO_OF_CELLS];
	uint8 oldValues[NO_OF_CELLS];

	VARLC_writeAttribBytIntoArray(MatrArray);	      /* copy attribute bytes and matrices into an array */
	
	VARLC_writeLCodWrdIntoArray(EEP_DA_DIAG_DATA_VARCODELONG_AU8, oldValues); /* split the long code word into its code cells */
	VARLC_writeLCodWrdIntoArray(LCW, desiredValues);                          /* split the long code word into its code cells */
	
	for(i=0;i<NO_OF_CELLS;i++)
	{
		if( (desiredValues[i] != oldValues[i]) && (GETBIT_B(MatrArray[i].Attr, 1)) )
		{
			return(TRUE);
		}
	}
	return(FALSE);
    /* MISRA rule 82: "DVARLC_checkAttribBit1() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"



/****************************************************************
process: check_CK_double
purpose: checks CK_double criteria whether the combination of code
		 cells is valid
input:	 uint8*  CodeCells: array containing all code cells
							(long code word splitted into its cells)
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
static uint8 check_CK_double(const uint8* CodeCells)
{
	uint8 i, j, B_temp;
	uint8 already_checked[24] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
	Wrd Codecombination[24][2];

	/* copy code combinations into an array, so they can processed in a loop */
	Codecombination[0][COND1].wrd       = KW_CKDBL_00_1;
	Codecombination[0][MANDATORY].wrd   = KW_CKDBL_00_2;
	Codecombination[1][COND1].wrd       = KW_CKDBL_01_1;
	Codecombination[1][MANDATORY].wrd   = KW_CKDBL_01_2;
	Codecombination[2][COND1].wrd       = KW_CKDBL_02_1;
	Codecombination[2][MANDATORY].wrd   = KW_CKDBL_02_2;
	Codecombination[3][COND1].wrd       = KW_CKDBL_03_1;
	Codecombination[3][MANDATORY].wrd   = KW_CKDBL_03_2;
	Codecombination[4][COND1].wrd       = KW_CKDBL_04_1;
	Codecombination[4][MANDATORY].wrd   = KW_CKDBL_04_2;
	Codecombination[5][COND1].wrd       = KW_CKDBL_05_1;
	Codecombination[5][MANDATORY].wrd   = KW_CKDBL_05_2;
	Codecombination[6][COND1].wrd       = KW_CKDBL_06_1;
	Codecombination[6][MANDATORY].wrd   = KW_CKDBL_06_2;
	Codecombination[7][COND1].wrd       = KW_CKDBL_07_1;
	Codecombination[7][MANDATORY].wrd   = KW_CKDBL_07_2;
	Codecombination[8][COND1].wrd       = KW_CKDBL_08_1;
	Codecombination[8][MANDATORY].wrd   = KW_CKDBL_08_2;
	Codecombination[9][COND1].wrd       = KW_CKDBL_09_1;
	Codecombination[9][MANDATORY].wrd   = KW_CKDBL_09_2;
	Codecombination[10][COND1].wrd      = KW_CKDBL_10_1;
	Codecombination[10][MANDATORY].wrd  = KW_CKDBL_10_2;
	Codecombination[11][COND1].wrd      = KW_CKDBL_11_1;
	Codecombination[11][MANDATORY].wrd  = KW_CKDBL_11_2;
	Codecombination[12][COND1].wrd      = KW_CKDBL_12_1;
	Codecombination[12][MANDATORY].wrd  = KW_CKDBL_12_2;
	Codecombination[13][COND1].wrd      = KW_CKDBL_13_1;
	Codecombination[13][MANDATORY].wrd  = KW_CKDBL_13_2;
	Codecombination[14][COND1].wrd      = KW_CKDBL_14_1;
	Codecombination[14][MANDATORY].wrd  = KW_CKDBL_14_2;
	Codecombination[15][COND1].wrd      = KW_CKDBL_15_1;
	Codecombination[15][MANDATORY].wrd  = KW_CKDBL_15_2;
	Codecombination[16][COND1].wrd      = KW_CKDBL_16_1;
	Codecombination[16][MANDATORY].wrd  = KW_CKDBL_16_2;
	Codecombination[17][COND1].wrd      = KW_CKDBL_17_1;
	Codecombination[17][MANDATORY].wrd  = KW_CKDBL_17_2;
	Codecombination[18][COND1].wrd      = KW_CKDBL_18_1;
	Codecombination[18][MANDATORY].wrd  = KW_CKDBL_18_2;
	Codecombination[19][COND1].wrd      = KW_CKDBL_19_1;
	Codecombination[19][MANDATORY].wrd  = KW_CKDBL_19_2;
	Codecombination[20][COND1].wrd      = KW_CKDBL_20_1;
	Codecombination[20][MANDATORY].wrd  = KW_CKDBL_20_2;
	Codecombination[21][COND1].wrd      = KW_CKDBL_21_1;
	Codecombination[21][MANDATORY].wrd  = KW_CKDBL_21_2;
	Codecombination[22][COND1].wrd      = KW_CKDBL_22_1;
	Codecombination[22][MANDATORY].wrd  = KW_CKDBL_22_2;
	Codecombination[23][COND1].wrd      = KW_CKDBL_23_1;
	Codecombination[23][MANDATORY].wrd  = KW_CKDBL_23_2;

	/* CKDBL_x_1	highbyte: cell number of condition 		 */
	/*                  lowbyte	: value of condition       		 */
	/* CKDBL_x_2    highbyte: cell number of mandatory value */
	/*                  lowbyte : mandatory value                */

	for(i=0; i<24; i++)
	{
 		/* do we have to check this code combination */
 		if(!already_checked[i])
 		{
 			/* do the cell numbers exist to which the code combination points */
 			if((COND1_CELLNO(i) < NO_OF_CELLS) && (MANDATORY_CELLNO(i) < NO_OF_CELLS))
 			{
 				/* do condition of code combination matches to value of code cell */
				if(CodeCells[COND1_CELLNO(i)] == COND1_VAL(i))
 				{
 					B_temp = FALSE;
					/* check whether there are code combinations, with the same condition which refer to the */
					/* same code cell																		 */
					for(j=i; j < 24; j++)
 					{
						if( (COND1_CELLNO(j) == COND1_CELLNO(i)) && (COND1_VAL(i) == COND1_VAL(j)) &&
							(MANDATORY_CELLNO(i) == MANDATORY_CELLNO(j))                              )
						{
							already_checked[j] = TRUE;
							if(CodeCells[MANDATORY_CELLNO(j)] == MANDATORY_VAL(j))
 							{
 								B_temp = TRUE;
							}
						}
  					}
					if(!B_temp)
					{
						lcfailchk  = 2;
						lcfailcell = MANDATORY_CELLNO(i);
						return FALSE;
					}
 				}
 			}
 		}
 	}
	lcfailchk  = 0xFF;
	lcfailcell = 0xFF;
	return TRUE;
    /* MISRA rule 82: "check_CK_double() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/****************************************************************
process: check_CK_triple
purpose: checks CK_triple criteria whether the combination of code
		 cells is valid
input:	 uint8*  CodeCells: array containing all code cells
							(long code word splitted into its cells)
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
static uint8 check_CK_triple(const uint8* CodeCells)
{
	uint8 i, j, B_temp;
	uint8 already_checked[8] = {0,0,0,0,0,0,0,0};
	Wrd Codecombination[8][3];

	/* copy code combinations into an array, so they can processed in a loop */
	Codecombination[0][COND1].wrd      = KW_CKTRP_00_1;
	Codecombination[0][COND2].wrd      = KW_CKTRP_00_2;
	Codecombination[0][MANDATORY].wrd  = KW_CKTRP_00_3;

	Codecombination[1][COND1].wrd      = KW_CKTRP_01_1;
	Codecombination[1][COND2].wrd      = KW_CKTRP_01_2;
	Codecombination[1][MANDATORY].wrd  = KW_CKTRP_01_3;

	Codecombination[2][COND1].wrd      = KW_CKTRP_02_1;
	Codecombination[2][COND2].wrd      = KW_CKTRP_02_2;
	Codecombination[2][MANDATORY].wrd  = KW_CKTRP_02_3;

	Codecombination[3][COND1].wrd      = KW_CKTRP_03_1;
	Codecombination[3][COND2].wrd      = KW_CKTRP_03_2;
	Codecombination[3][MANDATORY].wrd  = KW_CKTRP_03_3;

	Codecombination[4][COND1].wrd      = KW_CKTRP_04_1;
	Codecombination[4][COND2].wrd      = KW_CKTRP_04_2;
	Codecombination[4][MANDATORY].wrd  = KW_CKTRP_04_3;

	Codecombination[5][COND1].wrd      = KW_CKTRP_05_1;
	Codecombination[5][COND2].wrd      = KW_CKTRP_05_2;
	Codecombination[5][MANDATORY].wrd  = KW_CKTRP_05_3;

	Codecombination[6][COND1].wrd      = KW_CKTRP_06_1;
	Codecombination[6][COND2].wrd      = KW_CKTRP_06_2;
	Codecombination[6][MANDATORY].wrd  = KW_CKTRP_06_3;

	Codecombination[7][COND1].wrd      = KW_CKTRP_07_1;
	Codecombination[7][COND2].wrd      = KW_CKTRP_07_2;
	Codecombination[7][MANDATORY].wrd  = KW_CKTRP_07_3;



	/* CKTRP_x_1	highbyte: cell number of condition1 		 */
	/*                  lowbyte	: value of condition1       		 */
	/* CKTRP_x_2	highbyte: cell number of condition2 		 */
	/*                  lowbyte	: value of condition2       		 */
	/* CKTRP_x_3    highbyte: cell number of mandatory value */
	/*                  lowbyte : mandatory value                */

	for(i=0; i<8; i++)
	{
 		/* do we have to check this code combination */
 		if(!already_checked[i])
 		{
 			/* do the cell numbers exist to which the code combination points */
 			if((COND1_CELLNO(i) < NO_OF_CELLS) && (COND2_CELLNO(i) < NO_OF_CELLS) &&
			   (MANDATORY_CELLNO(i) < NO_OF_CELLS)  )
 			{
 				/* do condition of code combination matches to value of code cell */
				if( (CodeCells[COND1_CELLNO(i)] == COND1_VAL(i)) && (CodeCells[COND2_CELLNO(i)] == COND2_VAL(i)) )
 				{
 					B_temp = FALSE;
					/* check whether there are code combinations, with the same condition which refer to the */
					/* same code cell																		 */
					for(j=i; j < 8; j++)
 					{
						if( (COND1_CELLNO(j) == COND1_CELLNO(i)) && (COND1_VAL(i) == COND1_VAL(j)) &&
							(COND2_CELLNO(j) == COND2_CELLNO(i)) && (COND2_VAL(i) == COND2_VAL(j)) &&
							(MANDATORY_CELLNO(i) == MANDATORY_CELLNO(j))                              )
						{
							already_checked[j] = TRUE;
							if(CodeCells[MANDATORY_CELLNO(j)] == MANDATORY_VAL(j))
 							{
 								B_temp = TRUE;
							}
						}
  					}
					if(!B_temp)
					{
						lcfailchk  = 3;
						lcfailcell = MANDATORY_CELLNO(i);
						return FALSE;
					}
 				}
 			}
 		}
 	}
	lcfailchk  = 0xFF;
	lcfailcell = 0xFF;
	return TRUE;
    /* MISRA rule 82: "check_CK_triple() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/****************************************************************
process: check_vartabc
purpose: checks if there is an entry in vartabc corresponding to
		 the value of each code cell
input:	 uint8* CodeCells: array containing all code cells
					       (long code word splitted into its cells)
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
static bool check_vartabc(const uint8* CodeCells)
{
	uint16 i;
	uint8 B_found;
	uint8 actCellNo;
	uint8 actVkNo;

	B_found = FALSE;

	actCellNo = VARTABC[0].TabCellNo;
	actVkNo   = VARTABC[0].TabVkNo;

	for(i=0;i<ANZ_VARTABC;i++)
	{
		if(VARTABC[i].TabVkNo != actVkNo)
		{
			actVkNo = VARTABC[i].TabVkNo;
			if(!B_found)
			{
				lcfailchk  = 0;
				lcfailcell = VARTABC[MAXIMUM((i-1),0)].TabCellNo;
				return FALSE; /* error : value of LaCoWa not found in VARTABC */
			}
			B_found = FALSE;
		}
		else
		{
			if(VARTABC[i].TabCellNo != actCellNo)
			{
				return FALSE;  /* change of cell number, but no change of vk*-variable -> error in VARTABC */
			}
		}

		actCellNo = VARTABC[i].TabCellNo;

		if(CodeCells[actCellNo] == VARTABC[i].TabCellVal)
		{
			B_found = TRUE;
		}

	}
	if(!B_found)
	{
		lcfailchk  = 0;
		lcfailcell = VARTABC[i].TabCellNo;
		return FALSE;  /* check of last element failed */
	}
	lcfailchk  = 0xFF;
	lcfailcell = 0xFF;
	return TRUE;
    /* MISRA rule 82: "check_vartabc() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/****************************************************************
process: set_vk_by_vartabc
purpose: checks if there is an entry in vartabc corresponding to the value of each code cell if ALL
         code cells are valid, the vk-variables are set
input:	 uint8* LCW : long code word
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
static bool set_vk_by_vartabc(const volatile uint8* LCW)
{
    uint16 i;
    uint16 monitor_line = 0;
    uint8 B_found;
    uint8 actCellNo;
    uint8 actVkNo;
    uint8 vkArray[NO_OF_VK_VAR];
    uint8 CodeCells[NO_OF_CELLS];

	VARLC_writeLCodWrdIntoArray(LCW, CodeCells);

	B_found = FALSE;

	actCellNo = VARTABC[0].TabCellNo;
	actVkNo   = VARTABC[0].TabVkNo;

	for(i=0;i<ANZ_VARTABC;i++)
	{
		if(VARTABC[i].TabVkNo != actVkNo)
		{
			actVkNo = VARTABC[i].TabVkNo;
			if(!B_found)
			{
				return FALSE; /* error : value of LaCoWa not found in VARTABC */
			}
			B_found = FALSE;
		}
		else
		{
			if(VARTABC[i].TabCellNo != actCellNo)
			{
				return FALSE;  /* change of cell number, but no change of vk*-variable -> error in VARTABC */
			}
		}

		actCellNo = VARTABC[i].TabCellNo;

		if(CodeCells[actCellNo] == VARTABC[i].TabCellVal)
		{
			B_found = TRUE;
			vkArray[actVkNo] = VARTABC[i].TabCriteria;
			if(VARTABC[i].TabVkNo == MONITORED_VK)
			{
				monitor_line = i;
			}
		}
	}
	if(!B_found)
	{
		return FALSE;  /* check of last element failed */
	}

	/* CHECK SUCCESSFUL FINISHED */
	VARLC_set_vk_variables(vkArray);
	VARLC_set_LoginLabels(CodeCells);

	/* data for monitoring functions */
	prepare_monitoring(monitor_line, LCW);

	return TRUE;
    /* MISRA rule 82: "set_vk_by_vartabc() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"


#if (SY_VARTEST == 1)

/****************************************************************
process: setVarCriteria
purpose: checks if the code word is valid and if there is an entry
		 in vartabc corresponding to the value of each code cell
		 if everything is alright the vk*-variables are set
input:	 uint8* LCW: pointer to array containing long code word
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
bool setVarCriteria(const uint8* LCW)
{
	uint8 CodeCells[NO_OF_CELLS];

	VARLC_writeLCodWrdIntoArray(LCW, CodeCells);  /* split the long code word into its code cells */

	if(checkCodMatrix(CodeCells) && check_CK_double(CodeCells) && check_CK_triple(CodeCells))
	{
		if(set_vk_by_vartabc(LCW))
		{
			return TRUE;
		}
	}
	return FALSE;
    /* MISRA rule 82: "setVarCriteria() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

#endif


#define START_SECTION_Task_r100ms
#include "pragma.h"
uint8 DVARLC_writeCWCS2EEPROM(uint8* LCW)
{
	uint16 chksum;
    uint8 retVal;

	chksum = DVARLC_calcEepCsvklcw(LCW);

	/* write the long code word and the checksum back to EEPROM-mirror */
	retVal = Eep_WriteRam(EEP_DIAG_DATA_VARCODELONG_AU8, (uint8 *) LCW);
    if(retVal == EEP_WRITERAM_I_SUCCEEDED)
    {
        return(Eep_WriteRam(EEP_DIAG_DATA_VARCODELONGCHSMON_U16, (uint8 *) &chksum)  );
        /* MISRA rule 45: "Casting to different object pointer type" cannot be avoided */
    }
    else
    {
        return (retVal);
    }
    /* MISRA rule 82: "DVARLC_writeCWCS2EEPROM() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"


/****************************************************************
process: DVARLC_calcEepCsvklcw
purpose: calculate checksum which is stored in EEPROM, needed for
         monitoring
input:	 uint8* LCW: pointer to array containing long code word
output:	 EEPROM-checksum for monitoring
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
uint16 DVARLC_calcEepCsvklcw(uint8* LCW)
{
	/* MISRA rule 81: "The object addressed by the pointer 'LCW' is not modified in this function. */ 
	/* The use of 'const' should be considered to indicate that it never changes" violated intentionally */
	uint16 i;
	uint16 line = 0;
	uint8 CodeCells[NO_OF_CELLS];

	VARLC_writeLCodWrdIntoArray(LCW, CodeCells);

	/* determinate used line in vartabc */
	for(i=0; i<ANZ_VARTABC; i++)
	{
		if((VARTABC[i].TabVkNo == MONITORED_VK) && (VARTABC[i].TabCellVal == CodeCells[VARTABC[i].TabCellNo]))
		{
			line = i;
		}
	}

	/* determinate checksum */
	return ~((uint16)(LCW[0] + LCW[1] + LCW[2] + LCW[3] + LCW[4] + LCW[5] + LCW[6] + LCW[7] +
			 VARTABC[line].TabCellNo  +	VARTABC[line].TabVkNo                      +
			 VARTABC[line].TabCellVal +	VARTABC[line].TabCriteria                   ));
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/****************************************************************
process: DVARLC_setVarCriteria
purpose: only called by tester
		 same as setVarCriteria plus clear fault code memory
input:	 uint8* LCW: pointer to array containing long code word
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"

DFES_VisType DVARLC_FltVis;

bool DVARLC_setVarCriteria(uint8* LCW)
{
    /* MISRA rule 81: "The object addressed by the pointer 'LCW' is not modified in this function. */ 
	/* The use of 'const' should be considered to indicate that it never changes" violated intentionally */
	uint8 CodeCells[NO_OF_CELLS];

	VARLC_writeLCodWrdIntoArray(LCW, CodeCells);  /* split the long code word into its code cells */

	if(set_vk_by_vartabc(LCW))
	{
		/* set visibility to DFES_FLT_ALL : All diagnostic platform relevant faults */
		DFES_VisSet (&DVARLC_FltVis, DFES_VIS_CLS_ALL, DFES_VIS_ST_ALL,DFES_VIS_FLT_NO);
		/* clear all visisble entries in fault code memory */
		DFES_VisClr(DFES_VIS_CLS_ALL, DFES_VIS_ST_ALL);
		/* MISRA rule 86: "DFES_ClrAll returns a value which is not being used" violated intentionally */          
		return TRUE;
	}

	return FALSE;
    /* MISRA rule 82: "DVARLC_setVarCriteria() has more than one 'return' path" violated intentionally */
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/****************************************************************
process: DVARLC_checkVarCriteria
purpose: checks if the code word is valid and if there is an entry
		 in vartabc corresponding to the value of each code cell
input:	 uint8* LCW: pointer to array containing long code word
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
bool DVARLC_checkVarCriteria(uint8* LCW)
{
	/* MISRA rule 81: "The object addressed by the pointer 'LCW' is not modified in this function. */ 
	/* The use of 'const' should be considered to indicate that it never changes" violated intentionally */
	uint8 CodeCells[NO_OF_CELLS];

	VARLC_writeLCodWrdIntoArray(LCW, CodeCells);  /* split the long code word into its code cells */

	return (checkCodMatrix(CodeCells) && check_CK_double(CodeCells) &&
	   		check_CK_triple(CodeCells) && check_vartabc(CodeCells));
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

/****************************************************************
process: DVARLC_checkTesterCond
purpose: indicates whether the conditions for changing the long
         code word are given
input:	 none
output:	 TRUE: valid FALSE: invalid
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
bool DVARLC_checkTesterCond(void)
{
	return (GET_B_kl15 && (nmot == 0));
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"

#endif /* (SY_VARL > 0) */


/*{processes...}*/

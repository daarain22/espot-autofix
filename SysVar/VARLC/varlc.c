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


#define     VARLC_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include   "varlc.h"
#include   <varlc.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef SY_LUEKONF
    #error >>>> 'SY_LUEKONF' not defined!
#endif

#ifndef SY_VARL
    #error >>>> 'SY_VARL' not defined!
#endif

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */



/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */


/*{macro_definition...}*/

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */

/*{static_ram_definition...}*/
/*{static_bitstruktur_definition...}*/

/* Local Constant Definitions											*/
/* ===============================================                      */

#if (SY_VARL > 0)


const T_vartabc VARTABC[ANZ_VARTABC] =
{		/* CodCellNo,		VkNo,		CodCellValue, 	vk*Value,  */
			
			{MARKE_CC,		MARKE_VK,		1,				0},	  /* Marke */
			{MARKE_CC,		MARKE_VK,		2,				1},
			{MARKE_CC,		MARKE_VK,		3,				1},
			{MARKE_CC,		MARKE_VK,		4,				1},
			{MARKE_CC,		MARKE2_VK,		1,				1},	  /* Marke2 */
			{MARKE_CC,		MARKE2_VK,		2,				0},
			{MARKE_CC,		MARKE2_VK,		3,				1},
			{MARKE_CC,		MARKE2_VK,		4,				0},
			{FZGTYP_CC,		FZGTYP_VK,		0,				0},		/* FzgTyp */
			{FZGTYP_CC,		FZGTYP_VK,		1,				0},
			{FZGTYP_CC,		FZGTYP_VK,		2,				0},
			{FZGTYP_CC,		FZGTYP_VK,		3,				1},
			{FZGTYP_CC,		FZGTYP_VK,		4,				0},
			{FZGTYP_CC,		FZGTYP2_VK,		0,				0},		/* FzgTyp2 */
			{FZGTYP_CC,		FZGTYP2_VK,		1,				0},
			{FZGTYP_CC,		FZGTYP2_VK,		2,				0},
			{FZGTYP_CC,		FZGTYP2_VK,		3,				1},
			{FZGTYP_CC,		FZGTYP2_VK,		4,				2},
            		{FZGTYP_CC,		FZGTYP3_VK,		0,				0},		/* FzgTyp3 */
			{FZGTYP_CC,		FZGTYP3_VK,		1,				0},
			{FZGTYP_CC,		FZGTYP3_VK,		2,				0},
			{FZGTYP_CC,		FZGTYP3_VK,		3,				0},
			{FZGTYP_CC,		FZGTYP3_VK,		4,				1},
            		{FZGTYP_CC,		FZGTYP4_VK,		0,				0},		/* FzgTyp4 */
			{FZGTYP_CC,		FZGTYP4_VK,		1,				1},
			{FZGTYP_CC,		FZGTYP4_VK,		2,				0},
			{FZGTYP_CC,		FZGTYP4_VK,		3,				0},
			{FZGTYP_CC,		FZGTYP4_VK,		4,				0},
            		{FZGTYP_CC,		FZGTYP5_VK,		0,				0},		/* FzgTyp5 */
			{FZGTYP_CC,		FZGTYP5_VK,		1,				1},
			{FZGTYP_CC,		FZGTYP5_VK,		2,				0},
			{FZGTYP_CC,		FZGTYP5_VK,		3,				2},
			{FZGTYP_CC,		FZGTYP5_VK,		4,				0},
			{ABSMKT_CC,		ABSMKT_VK,		0,				0},     /* Absatzmarkt1 */
			{ABSMKT_CC,		ABSMKT_VK,		1,				0},
			{ABSMKT_CC,		ABSMKT_VK,		2,				1},
			{ABSMKT_CC,		ABSMKT_VK,		4,				0},
			{ABSMKT_CC,		ABSMKT_VK,		8,				0},
			{ABSMKT_CC,		ABSMKT_VK,	        16,				0},
			{ABSMKT_CC,		ABSMKT2_VK,		0,				0},     /* Absatzmarkt2 */
			{ABSMKT_CC,		ABSMKT2_VK,		1,				2},
			{ABSMKT_CC,		ABSMKT2_VK,		2,				0},
			{ABSMKT_CC,		ABSMKT2_VK,		4,				0},
			{ABSMKT_CC,		ABSMKT2_VK,		8,				0},
			{ABSMKT_CC,		ABSMKT2_VK,		16,				1},
			{ABGVAR_CC,		ABGVAR_VK,		0,				0},		/* Abgasvariante */
			{ABGVAR_CC,		ABGVAR_VK,		1,				1},
			{ABGVAR_CC,		ABGVAR_VK,		2,				0},
			{ABGVAR_CC,		ABGVAR_VK,		3,				0},
			{ABGVAR_CC,		ABGVAR_VK,		4,				0},
			{ABGVAR_CC,		ABGVAR_VK,		5,				0},
			{ABGVAR_CC,		ABGVAR_VK,		6,				0},
			{ABGVAR_CC,		ABGVAR_VK,		7,				0},
			{ABGVAR_CC,		ABGVAR_VK,		8,				0},
			{ABGVAR_CC,		ABGVAR_VK,		9,				0},
			{ABGVAR_CC,		ABGVAR_VK,		10,				0},
			{ABGVAR_CC,		ABGVAR_VK,		11,				0},
			{ABGVAR_CC,		ABGVAR_VK,		12,				0},
			{ABGVAR_CC,		ABGVAR_VK,		13,				0},
			{ABGVAR_CC,		ABGVAR2_VK,		0,				0},		/* Abgasvariante2 */
			{ABGVAR_CC,		ABGVAR2_VK,		1,				0},
			{ABGVAR_CC,		ABGVAR2_VK,		2,				1},
			{ABGVAR_CC,		ABGVAR2_VK,		3,				1},
			{ABGVAR_CC,		ABGVAR2_VK,		4,				1},
			{ABGVAR_CC,		ABGVAR2_VK,		5,				2},
			{ABGVAR_CC,		ABGVAR2_VK,		6,				2},
			{ABGVAR_CC,		ABGVAR2_VK,		7,				2},
			{ABGVAR_CC,		ABGVAR2_VK,		8,				2},
			{ABGVAR_CC,		ABGVAR2_VK,		9,				2},
			{ABGVAR_CC,		ABGVAR2_VK,		10,				2},
			{ABGVAR_CC,		ABGVAR2_VK,		11,				2},
			{ABGVAR_CC,		ABGVAR2_VK,		12,				1},
			{ABGVAR_CC,		ABGVAR2_VK,		13,				1},
			{DADRKR_CC,		DADRKR_VK,		0,				0},		/* Dampfdruck kritisch */
			{DADRKR_CC,		DADRKR_VK,		1,				1},
			{KRAQU_CC,		KRAQU_VK,		0,				0},		/* Kraftstoffqualitaet */
			{KRAQU_CC,		KRAQU_VK,		1,				0},
			{KRAQU_CC,		KRAQU_VK,		2,				1},
			{GEART_CC,		PEDCH_VK,		0,				0},		/* vkPedCh, needed for monitoring functions */
			{GEART_CC,		PEDCH_VK,		1,				1},
			{GEART_CC,		PEDCH_VK,		2,				2},
			{GEART_CC,		PEDCH_VK,		3,				1},
			{GEART_CC,		PEDCH_VK,		4,				1},
			{GEART_CC,		GEART1_VK,		0,				0},		/* Getriebeart 1*/
			{GEART_CC,		GEART1_VK,		1,				2},
			{GEART_CC,		GEART1_VK,		2,				3},
			{GEART_CC,		GEART1_VK,		3,				2},
			{GEART_CC,		GEART1_VK,		4,				1},
			{GEART_CC,		GEART2_VK,		0,				0},		/* Getriebeart 2*/
			{GEART_CC,		GEART2_VK,		1,				1},
			{GEART_CC,		GEART2_VK,		2,				2},
			{GEART_CC,		GEART2_VK,		3,				1},
			{GEART_CC,		GEART2_VK,		4,				1},
			{GEART_CC,		GEART3_VK,		0,				0},		/* Getriebeart 3*/
			{GEART_CC,		GEART3_VK,		1,				1},
			{GEART_CC,		GEART3_VK,		2,				1},
			{GEART_CC,		GEART3_VK,		3,				1},
			{GEART_CC,		GEART3_VK,		4,				1},
			{GEART_CC,		GEART4_VK,		0,				0},		/* Getriebeart 4*/
			{GEART_CC,		GEART4_VK,		1,				0},
			{GEART_CC,		GEART4_VK,		2,				1},
			{GEART_CC,		GEART4_VK,		3,				0},
			{GEART_CC,		GEART4_VK,		4,				0},
			{GEART_CC,		GEART5_VK,		0,				0},		/* Getriebeart 5*/
			{GEART_CC,		GEART5_VK,		1,				1},
			{GEART_CC,		GEART5_VK,		2,				2},
			{GEART_CC,		GEART5_VK,		3,				1},
			{GEART_CC,		GEART5_VK,		4,				2},
			{GEART_CC,		GEART6_VK,		0,				0},		/* Getriebeart 6*/
			{GEART_CC,		GEART6_VK,		1,				1},
			{GEART_CC,		GEART6_VK,		2,				3},
			{GEART_CC,		GEART6_VK,		3,				2},
			{GEART_CC,		GEART6_VK,		4,				2},
			{GEART_CC,		GEART7_VK,		0,				0},		/* Getriebeart 7*/
			{GEART_CC,		GEART7_VK,		1,				0},
			{GEART_CC,		GEART7_VK,		2,				2},
			{GEART_CC,		GEART7_VK,		3,				0},
			{GEART_CC,		GEART7_VK,		4,				1},
			{GEART_CC,		GEART8_VK,		0,				0},		/* Getriebeart 8*/
			{GEART_CC,		GEART8_VK,		1,				1},
			{GEART_CC,		GEART8_VK,		2,				0},
			{GEART_CC,		GEART8_VK,		3,				0},
			{GEART_CC,		GEART8_VK,		4,				0},
			{ASRESP_CC,    		ASRESP_VK,  		0,  		                0},      /* ASR/ESP */
			{ASRESP_CC,     	ASRESP_VK,     		1,			        1},
			{FRQTRO_CC,		FRQTRO_VK,		0,				0},		/* FrontQuattro */
			{FRQTRO_CC,		FRQTRO_VK,		1,				1},
			{KLIMA_CC,		KLIMA_VK,		0,				0},		/* Klima */
			{KLIMA_CC,		KLIMA_VK,		1,				1},
			{GRAADR_CC,		ADR_VK,			0,				0},		/* ADR */
			{GRAADR_CC,		ADR_VK,			1,				0},
			{GRAADR_CC,		ADR_VK,			2,				1},
			{GRAADR_CC,		ADR_VK,			3,				1},
			{ELZWP_CC,		ELZWP_VK,		0,				0},		/* elektrische Zusatzwasserpumpe */
			{ELZWP_CC,		ELZWP_VK,		1,				1},
			{ELZWP_CC,		ELZWP_VK,		2,				2},
			{QSP_CC,		QSP_VK,			0,				0},           /* Quattro Sport */
			{QSP_CC,		QSP_VK,			1,				1},
			{VEHPARK_CC,		VEHPARK_VK,		0,				0},           /* Einparkhilfe */ 
			{VEHPARK_CC,		VEHPARK_VK,		1,				1},
			{STRSTP_CC,		STRSTP_VK,		0,				0},           /* Start Stop */ 
			{STRSTP_CC,		STRSTP_VK,		1,				1}
};          /* remember to update ANZ_VARTABC in varlc.h !!! */

/* Global Prototypes				                                    */
/* ===================================                                  */




/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/

/* Exported RAM-Definitions                                             */
/* ========================												*/

/* MONITORING */
/* the following data is needed by %DVARLC to calculate the checksums for */
/* the monitoring functions                                               */
/* MONITORED_VK : index of monitored vk-variable (defined in varlc.h)     */
/* vk_monitored : pointer to vk-variable		 (defined in varlc.c)     */
const uint8* vk_monitored = &vkPedCh;

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */

/*{data_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_data_definition...}*/

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/

/****************************************************************
process: VARLC_writeLCodWrdIntoArray
purpose: splits the long code word into its cells and writes it into
		 the array, to which the pointer 'Array' points
input:	 uint8* LCodWrd: pointer to array containing long code word
		 uint8* Array  : pointer to array in which the information of each code
						 cell is written (array must have size of NO_OF_CELLS)
output:	 none
****************************************************************/
#define START_SECTION_Task_r200ms
#include "pragma.h"
void VARLC_writeLCodWrdIntoArray(const volatile uint8* LCodWrd, uint8 *Array)
{
	Array[MARKE_CC]  = (LCodWrd[0] & 0x7);
	Array[FREI0_CC]  = ((LCodWrd[0] >> 3) & 0x7);	 
	Array[LENKER_CC] = ((LCodWrd[0] >> 6) & 0x1);
	Array[V8HDZ_0_CC]= ((LCodWrd[0] >> 7) & 0x1);
	Array[FZGKL_CC]  = (LCodWrd[1] & 0x7);
	Array[FZGTYP_CC] = ((LCodWrd[1] >> 3) & 0x7);
	Array[FREI1_CC]  = ((LCodWrd[1] >> 6) & 0x3);
	Array[ABSMKT_CC] = LCodWrd[2];
	Array[ABGVAR_CC] = (LCodWrd[3] & 0xF);
	Array[DADRKR_CC] = ((LCodWrd[3] >> 4) & 0x1);
	Array[PARFIL_CC] = ((LCodWrd[3] >> 5) & 0x1);
	Array[KRAQU_CC]  = ((LCodWrd[3] >> 6) & 0x3);
	Array[GEART_CC]  = (LCodWrd[4] & 0x7);
	Array[GANGST_CC] = ((LCodWrd[4] >> 3) & 0x7);
	Array[VONAGE_CC] = ((LCodWrd[4] >> 6) & 0x1);
	Array[FREI3_CC]  = ((LCodWrd[4] >> 7) & 0x1);
	Array[ASRESP_CC] = (LCodWrd[5] & 0x1);
	Array[CAN_CC]    = ((LCodWrd[5] >> 1) & 0x1);
	Array[KLIMA_CC]  = ((LCodWrd[5] >> 2) & 0x1);
	Array[FRQTRO_CC] = ((LCodWrd[5] >> 3) & 0x1);
	Array[STDHZG_CC] = ((LCodWrd[5] >> 4) & 0x1);
	Array[AC4C_CC]   = ((LCodWrd[5] >> 5) & 0x1);
	Array[STRSTP_CC]  = ((LCodWrd[5] >> 6) & 0x1);
	Array[V8HDZ_1_CC]= ((LCodWrd[5] >> 7) & 0x1);
	Array[GRAADR_CC] = (LCodWrd[6] & 0x3);
	Array[NIVEAU_CC] = ((LCodWrd[6] >> 2) & 0x1);
	Array[ANHSTG_CC] = ((LCodWrd[6] >> 3) & 0x1);
	Array[KRAST_CC]  = ((LCodWrd[6] >> 4) & 0x3);
	Array[QSP_CC]    = ((LCodWrd[6] >> 6) & 0x1);
	Array[VEHPARK_CC]= ((LCodWrd[6] >> 7) & 0x1);
	Array[LUETAK_CC] = (LCodWrd[7] & 0x7);
	Array[ELUEF_CC]  = ((LCodWrd[7] >> 3) & 0x7);
	Array[ELZWP_CC]  = ((LCodWrd[7] >> 6) & 0x3);
}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"

/****************************************************************
process: VARLCwriteAttribBytIntoArray
purpose: writes attribute byte, pointer to code matrix and code 
		 matrix length into an array
input:	 T_CodeMatrix* Array: pointer to an array with the size 
		 of NO_OF_CELLS
output:	 none
****************************************************************/
void VARLC_writeAttribBytIntoArray(T_CodeMatrix *Array)
{
	Array[MARKE_CC].Attr        = KW_DVKAMARKE;
	Array[MARKE_CC].MatrData	= &KWB_DVKMMARKE(0);
	Array[MARKE_CC].MatrLen	    = AVKMMARKE;
	
	Array[FREI0_CC].Attr        = KW_DVKAFREI0;
	Array[FREI0_CC].MatrData	= &KWB_DVKMFREI0(0);
	Array[FREI0_CC].MatrLen	    = AVKMFREI0;

	Array[LENKER_CC].Attr       = KW_DVKALENKER;
	Array[LENKER_CC].MatrData	= &KWB_DVKMLENKER(0);
	Array[LENKER_CC].MatrLen    = AVKMLENKER;

	Array[V8HDZ_0_CC].Attr      = 0x20;
	Array[V8HDZ_0_CC].MatrData	= &DVKMDUMMY;
	Array[V8HDZ_0_CC].MatrLen   = 1;
	
	Array[FZGKL_CC].Attr        = KW_DVKAFZGKL;
	Array[FZGKL_CC].MatrData	= &KWB_DVKMFZGKL(0);
	Array[FZGKL_CC].MatrLen	    = AVKMFZGKL;
	
	Array[FZGTYP_CC].Attr       = KW_DVKAFZGTYP;
	Array[FZGTYP_CC].MatrData   = &KWB_DVKMFZGTYP(0);
	Array[FZGTYP_CC].MatrLen	= AVKMFZGTYP;
	
	Array[FREI1_CC].Attr        = KW_DVKAFREI1;
	Array[FREI1_CC].MatrData	= &KWB_DVKMFREI1(0);
	Array[FREI1_CC].MatrLen	    = AVKMFREI1;
	
	Array[ABSMKT_CC].Attr       = KW_DVKAABSMKT;
	Array[ABSMKT_CC].MatrData   = &KWB_DVKMABSMKT(0);
	Array[ABSMKT_CC].MatrLen	= AVKMABSMKT;
	
	Array[ABGVAR_CC].Attr       = KW_DVKAABGVAR;
	Array[ABGVAR_CC].MatrData   = &KWB_DVKMABGVAR(0);
	Array[ABGVAR_CC].MatrLen	= AVKMABGVAR;
	
	Array[DADRKR_CC].Attr       = KW_DVKADADRKR;
	Array[DADRKR_CC].MatrData   = &KWB_DVKMDADRKR(0);
	Array[DADRKR_CC].MatrLen	= AVKMDADRKR;
	
   	Array[PARFIL_CC].Attr       = KW_DVKAPARFIL;
	Array[PARFIL_CC].MatrData   = &KWB_DVKMPARFIL(0);
	Array[PARFIL_CC].MatrLen	= AVKMPARFIL;
	
	Array[KRAQU_CC].Attr        = KW_DVKAKRAQU;
	Array[KRAQU_CC].MatrData	= &KWB_DVKMKRAQU(0);
	Array[KRAQU_CC].MatrLen	    = AVKMKRAQU;
	
	Array[GEART_CC].Attr        = KW_DVKAGEART;
	Array[GEART_CC].MatrData	= &KWB_DVKMGEART(0);
	Array[GEART_CC].MatrLen	    = AVKMGEART;
	
	Array[GANGST_CC].Attr       = KW_DVKAGANGST;
	Array[GANGST_CC].MatrData   = &KWB_DVKMGANGST(0);
	Array[GANGST_CC].MatrLen	= AVKMGANGST;
	
	Array[VONAGE_CC].Attr       = KW_DVKAVONAGE;
	Array[VONAGE_CC].MatrData   = &KWB_DVKMVONAGE(0);
	Array[VONAGE_CC].MatrLen	= AVKMVONAGE;
	
	Array[FREI3_CC].Attr        = KW_DVKAFREI3;
	Array[FREI3_CC].MatrData	= &KWB_DVKMFREI3(0);
	Array[FREI3_CC].MatrLen	    = AVKMFREI3;
	
	Array[ASRESP_CC].Attr       = KW_DVKAASRESP;
	Array[ASRESP_CC].MatrData   = &KWB_DVKMASRESP(0);
	Array[ASRESP_CC].MatrLen	= AVKMASRESP;
	
	Array[CAN_CC].Attr          = KW_DVKACAN;
	Array[CAN_CC].MatrData	    = &KWB_DVKMCAN(0);
	Array[CAN_CC].MatrLen	    = AVKMCAN;
	
	Array[KLIMA_CC].Attr        = KW_DVKAKLIMA;
	Array[KLIMA_CC].MatrData	= &KWB_DVKMKLIMA(0);
	Array[KLIMA_CC].MatrLen	    = AVKMKLIMA;
	
	Array[FRQTRO_CC].Attr       = KW_DVKAFRQTRO;
	Array[FRQTRO_CC].MatrData   = &KWB_DVKMFRQTRO(0);
	Array[FRQTRO_CC].MatrLen	= AVKMFRQTRO;

	Array[STDHZG_CC].Attr       = KW_DVKASTDHZG;
	Array[STDHZG_CC].MatrData   = &KWB_DVKMSTDHZG(0);
	Array[STDHZG_CC].MatrLen	= AVKMSTDHZG;

	Array[AC4C_CC].Attr         = KW_DVKAAC4C;
	Array[AC4C_CC].MatrData     = &KWB_DVKMAC4C(0);
	Array[AC4C_CC].MatrLen	    = AVKMAC4C;
	
	Array[V8HDZ_1_CC].Attr      = 0x20;
	Array[V8HDZ_1_CC].MatrData	= &DVKMDUMMY;
	Array[V8HDZ_1_CC].MatrLen   = 1;
	
	Array[GRAADR_CC].Attr       = KW_DVKAGRAADR;
	Array[GRAADR_CC].MatrData   = &KWB_DVKMGRAADR(0);
	Array[GRAADR_CC].MatrLen	= AVKMGRAADR;
	
	Array[NIVEAU_CC].Attr       = KW_DVKANIVEAU;
	Array[NIVEAU_CC].MatrData   = &KWB_DVKMNIVEAU(0);
	Array[NIVEAU_CC].MatrLen	= AVKMNIVEAU;
	
	Array[ANHSTG_CC].Attr       = KW_DVKAANHSTG;
	Array[ANHSTG_CC].MatrData   = &KWB_DVKMANHSTG(0);
	Array[ANHSTG_CC].MatrLen	= AVKMANHSTG;
	
	Array[KRAST_CC].Attr        = KW_DVKAKRAST;
	Array[KRAST_CC].MatrData    = &KWB_DVKMKRAST(0);
	Array[KRAST_CC].MatrLen	    = AVKMKRAST;
	
	Array[QSP_CC].Attr          = KW_DVKAQSP;
	Array[QSP_CC].MatrData      = &KWB_DVKMQSP(0);
	Array[QSP_CC].MatrLen	    = AVKMQSP;
	
	Array[VEHPARK_CC].Attr        = KW_DVKAVEHPRK;
	Array[VEHPARK_CC].MatrData    = &KWB_DVKMVEHPRK(0);
	Array[VEHPARK_CC].MatrLen     = AVKMVEHPRK;
	
	Array[LUETAK_CC].Attr       = KW_DVKALUETAK;
	Array[LUETAK_CC].MatrData   = &KWB_DVKMLUETAK(0);
	Array[LUETAK_CC].MatrLen	= AVKMLUETAK;
	
	Array[ELUEF_CC].Attr        = KW_DVKAELUEF;
	Array[ELUEF_CC].MatrData	= &KWB_DVKMELUEF(0);
	Array[ELUEF_CC].MatrLen	    = AVKMELUEF;
	
	Array[ELZWP_CC].Attr        = KW_DVKAELZWP;
	Array[ELZWP_CC].MatrData	= &KWB_DVKMELZWP(0);
	Array[ELZWP_CC].MatrLen	    = AVKMELZWP;
	
	Array[STRSTP_CC].Attr        = KW_DVKASTRSTP;
	Array[STRSTP_CC].MatrData    = &KWB_DVKMSTRSTP(0);
	Array[STRSTP_CC].MatrLen     = AVKMSTRSTP;
}

/****************************************************************
process: VARLC_set_vk_variables
purpose: sets the value of the vk*-variables depending to the
		 entry of 'vkArray'
input:	 uint8* vkArray: pointer to array containing information
		 about how each vk*-variable has to be set
output:	 none
****************************************************************/
#define START_SECTION_Task_r200ms
#include "pragma.h"
void VARLC_set_vk_variables(const uint8* vkArray)
{
	/* write all vk-variables */
	vkMarke		= vkArray[MARKE_VK];
	vkMarke2	= vkArray[MARKE2_VK];
	vkFzgKl		= 0;
	vkFzgTyp	= vkArray[FZGTYP_VK];
    vkFzgTyp2	= vkArray[FZGTYP2_VK];
    vkFzgTyp3	= vkArray[FZGTYP3_VK];
    vkFzgTyp4	= vkArray[FZGTYP4_VK];
    vkFzgTyp5	= vkArray[FZGTYP5_VK];
	vkAbsMkt	= vkArray[ABSMKT_VK];
	vkAbsMkt2	= vkArray[ABSMKT2_VK];
	vkAbgVar	= vkArray[ABGVAR_VK];
	vkAbgVar2	= vkArray[ABGVAR2_VK];
	vkDaDrKr	= vkArray[DADRKR_VK];
	vkParFil	= 0;
	vkKraQual   = vkArray[KRAQU_VK];
	vkGeArt1	= vkArray[GEART1_VK];
	vkGeArt2	= vkArray[GEART2_VK];
	vkPedCh		= vkArray[PEDCH_VK];
	vkGeArt3	= vkArray[GEART3_VK];
	vkGeArt4	= vkArray[GEART4_VK];
	vkGeArt5	= vkArray[GEART5_VK];
	vkGeArt6	= vkArray[GEART6_VK];
	vkGeArt7	= vkArray[GEART7_VK];
	vkGeArt8	= vkArray[GEART8_VK];
	vkGangSt	= 0;
	vkVoNaGe	= 0;
	vkAsrEsp	= vkArray[ASRESP_VK];
	vkCAN		= 0;
	vkKlima		= vkArray[KLIMA_VK];
	vkFrQtro	= vkArray[FRQTRO_VK];
	vkADR		= vkArray[ADR_VK];
	vkNiveau	= 0;
	vkAnhSt		= 0;
	vkKraSt		= 0;
	vkQsp		= vkArray[QSP_VK];
	vkVehPark 	= vkArray[VEHPARK_VK];
	vkLueftAk	= 0;
	vkELuef		= 0;
	vkElZWP		= vkArray[ELZWP_VK];
}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"

/****************************************************************
process: VARLC_set_LoginLabels
purpose: sets the login labels
input:	 uint8* t_CodeCells: array containing all code cells
							(long code word splitted into its cells)
output:	 none
****************************************************************/
#define START_SECTION_Task_r200ms
#include "pragma.h"
void VARLC_set_LoginLabels(const uint8* CodeCells)
{
	/* determination of B_acc and B_acen */
	if(CodeCells[GRAADR_CC] == 2)
	{
		SET_B_acc;
		SET_B_accen;
		SET_B_fgrte;
	}
	else
	{
		CLR_B_acc;
		CLR_B_accen;
		PUT_B_fgrte(CodeCells[GRAADR_CC] == 1);
	}
	
	/* determination of B_lfw */
	PUT_B_lfw(CodeCells[NIVEAU_CC] > 0);

	/* determination of B_ludop and B_vzel */
	if(CodeCells[ELUEF_CC] == 6)
	{
		/* Doppelluefter mit Zusatzluefter */
		SET_B_ludop;
		SET_B_vzel;
	}
	else
	{
		if(CodeCells[ELUEF_CC] == 4)
		{
			/* Doppelluefter */
			SET_B_ludop;
		}
		else
		{
			CLR_B_ludop;
		}
		CLR_B_vzel;
	}

	Fan_bFan3Ena    = GET_B_vzel;

	/* determination of B_vzwp(2) */
	if(CodeCells[ELZWP_CC] == 2)
	{
		/* 2 ZWP */
		SET_B_vzwp;
		SET_B_vzwp2;
	}
	else
	{
		if(CodeCells[ELZWP_CC] == 1)
		{
			/* 1 ZWP */
			SET_B_vzwp;
		}
		else
		{
			CLR_B_vzwp;
		}
		CLR_B_vzwp2;
	}

	/* determination of B_hlon */
	#if (   ( ((SY_LUEKONF & 0x001)==0) && ((SY_LUEKONF & 0x002)!=0) ) \
		 || ( ((SY_LUEKONF & 0x080)==0) && ((SY_LUEKONF & 0x100)!=0) ) )
	if( (CodeCells[ELZWP_CC] == 1) || (CodeCells[ELZWP_CC] == 2) )
	{
		SET_B_hlon;
	}
	else
	#endif
	{
		CLR_B_hlon;
	}

	/* determination of B_luef1..3 */
	PUT_B_luef1(GETBIT_B(CodeCells[LUETAK_CC], 0));
	PUT_B_luef2(GETBIT_B(CodeCells[LUETAK_CC], 1));
	PUT_B_luef3(GETBIT_B(CodeCells[LUETAK_CC], 2));

	BasSvrAppl_swtCodCrCtlACC = CodeCells[GRAADR_CC];
	BasSvrAppl_swtCodTrlCtl   = CodeCells[ANHSTG_CC];
	BasSvrAppl_swtLCodHeater  = CodeCells[STDHZG_CC];
	BasSvrAppl_swtLCodAddPmp  = CodeCells[ELZWP_CC];
	BasSvrAppl_swtLCodACZone  = ((CodeCells[KLIMA_CC] > (uint8)0u) && (CodeCells[AC4C_CC] > (uint8)0u)) ? (uint8)1u : (uint8)0u;
	BasSvrAppl_swtLCodFanType = CodeCells[ELUEF_CC];
	BasSvrAppl_swtLCodFrQtro  = CodeCells[FRQTRO_CC];
	BasSvrAppl_swtLCodGbxType = CodeCells[GEART_CC];
	BasSvrAppl_swtLCodNiveau  = CodeCells[NIVEAU_CC];
    	BasSvrAppl_swtLCodAsrEsp  = CodeCells[ASRESP_CC];
    	BasSvrAppl_swtCodQsp  = CodeCells[QSP_CC];
    	BasSvrAppl_swtCodPark  = CodeCells[VEHPARK_CC];
	BasSvrAppl_swtLCodVehType  = CodeCells[FZGTYP_CC];
  	BasSvrAppl_swtLCodDriver  = CodeCells[LENKER_CC];
        BasSvrAppl_swtLCodStrtStp  = CodeCells[STRSTP_CC];
}
#define STOP_SECTION_Task_r200ms
#include "pragma.h"

#endif /* SY_VARL > 0 */

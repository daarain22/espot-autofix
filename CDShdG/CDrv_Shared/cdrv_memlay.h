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
   Macros to support flexible memory allocation with and without alignment(as specified by user)
   for CDRV modules.

   Sections supported:

   .CDRV_KNDET_edram  --> RAM_ED_KNDET( ) - allocation in EDRAM.
   .CDRV_ramfast   --> RAM_SBSS_FAST( ), RAM_DATA_FAST( ) ,
                       RAM_DATA_FASTALIGN(),RAM_SBSS_FASTALIGN() --> e.g. internal RAM

   .CDRV_ramslow   --> RAM_SBSS_SLOW( ), RAM_DATA_SLOW( ),
                       RAM_DATA_SLOWALIGN(),RAM_SBSS_SLOWALIGN()  --> e.g. external RAM

   .CDRV_codefast   --> CODE_FAST( )  --> e.g. scratch pad RAM
   .CDRV_codenorm   --> CODE_NORM( )  --> e.g. internal FLASH
   .CDRV_codeslow   --> CODE_SLOW( )  --> e.g. external FLASH

   .CDRV_constfast   --> CONST_FAST( ), CODE_FASTALIGN()  --> e.g. internal FLASH
   .CDRV_constslow   --> CONST_SLOW( )  CODE_SLOWALIGN()  --> e.g. external FLASH

   .CDRV_KNDET_ramfast      |
                            | --> special sections inserted for knock detection
   .CDRV_KNDET1_ramfast     |

   Note:
   alignment parameter must be always multiple of power of 2 i.e .. 2,4,8...
   Maximum suggested value is 8



   Usage:
      RAM_ED_KNDET(uint8 testvar10);
      RAM_SBSS_FAST(uint8 testvar2);
      RAM_SBSS_FAST8(uint8 testvar2);
      RAM_SBSS_SLOW(uint8 testvar2);
      RAM_SBSS_SLOW8(uint8 testvar2);
      RAM_DATA_FAST(uint8 testvar3) = 0;
      RAM_DATA_FAST8 (uint8 testvar3) = 0;
      RAM_DATA_SLOW(uint8 testvar3) = 0;
      RAM_DATA_SLOW8(uint8 testvar3) = 0;
      CODE_FAST( void testfktspram (void));
      CONST_SLOW(uint8 testvar5) = 0;
      CODE_FAST(void _main(void));
      CODE_NORM(testfkt1(uint8 par1));
      CODE_SLOW(testfkt2(uint8 par2));
      RAM_SBSS_FAST_KNDET(uint32  ctr22) = {0};
      RAM_SBSS_FAST_KNDET1(uint32  ctr23) = {0};
      RAM_SBSS_FASTALIGN(uint8 testvar,8) ;       ->  8 byte alignment
      RAM_SBSS_SLOWALIGN(uint8 testvar,8) ;       ->  8 byte alignment
      RAM_DATA_FASTALIGN(uint8 testvar,8) ;       ->  8 byte alignment
      RAM_DATA_SLOWALIGN(uint8 testvar,8) ;       ->  8 byte alignment
      CONST_FASTALIGN(uint8 par,4);         ->  4 byte alignment
      CONST_SLOWALIGN(uint8 par,4);         ->  4 byte alignment
*/



#ifndef _CDRV_MEMLAY_H
#define _CDRV_MEMLAY_H

#include <cdrv_memlay_conf.h>          /* memlay configuration          */

/* address modes possible */
#define NORM          1
#define ABSOLUTE      2
#define SMALL         3


#ifndef ADRMODE
    #error >>>>  'ADRMODE' undefined !   Must be defined in cdrv_memlay_conf.h !
#endif

/******************************************************************************/
/*                                                                            */
/* ADRMODE and the next defines are now in cdrv_conf.h                        */
/*                                                                            */
/* address modes possible                                                     */
/* #define NORM          1              allgemeine Adressierung  32 Bit       */
/* #define ABSOLUTE      2              absolute   Adressierung  18 Bit       */
/* #define SMALL         3              relative   Adressierung  16 Bit       */
/*                                                                            */
/* #define ADRMODE SMALL   or   NORM   or   ABSOLUTE                          */
/*                                                                            */
/******************************************************************************/


#if (ADRMODE == NORM)               /* allgemeine Adressierung  32 Bit */
#define CNST rodata.
#define DATA data.
#define SBSS bss.
#define FLAG 
#elif (ADRMODE == ABSOLUTE)         /* absolute   Adressierung  18 Bit */
#define CNST zrodata.
#define DATA zdata.
#define SBSS zbss.
#define FLAG    z
#elif (ADRMODE == SMALL)            /* relative   Adressierung  16 Bit */
#define CNST sdata.rodata.
#define DATA sdata.
#define SBSS sbss.
#define FLAG    s
#endif

                                    /* keine Umschaltung fuer KNDET... ! */
#define KNDETFLAG
#define KNDETSBSS bss.


#define RAMED(x)   x
#define RAMETKT(x) x

#define RAMFAST(x) x
#define RAMSLOW(x) x

#define CODEFAST(x) x
#define CODENORM(x) x
#define CODESLOW(x) x

#define CONSTFAST(x) x
#define CONSTSLOW(x) x

#define CODE   f=ax
#define RAM    f=aw
#define CDRV_CONST  f=a

#define STR(s) #s
#define XSTR(s) STR(s)
#define EXP(x) x
#define CAT(x,y) __attribute__ ((asection(x,y)))

#define NOREINI NoReIni
#define BYTE_1 a1           /*  8bit Alignment */
#define BYTE_2 a2           /* 16bit Alignment */
#define BYTE_4 a4           /* 32bit Alignment */



/****************** uninitialized data - edram ********************************/
/* allocation in EDRAM */
#define RAM_ED_KNDET(x) x
/****************** uninitialized data - edram ********************************/

/****************** uninitialized data - etkt ********************************/
/* allocation in ETKT */
#define RAM_ETKT_KNDET(x) x
/****************** uninitialized data - etkt ********************************/


/**********************************************************************/
/****************** uninitialized data ********************************/
/**********************************************************************/

/***************************/
/******* FAST **************/
/***************************/
/* uninitialized data, fast ram */
#define RAM_SBSS_FAST(x) x
 
/* uninitialized NoReIni data, fast ram */
#define RAM_SBSS_NOREINI_FAST(x) x


/******* FAST 8BIT *******/
/* uninitialized data, fast ram, 8bit */
#define RAM_SBSS_FAST8(x) x
 
/* uninitialized NoReIni data, fast ram, 8bit */
#define RAM_SBSS_NOREINI_FAST8(x) x

/******* FAST 16BIT *******/
/* uninitialized data, fast ram, 16bit */
#define RAM_SBSS_FAST16(x) x
 
/* uninitialized NoReIni data, fast ram, 16bit */
#define RAM_SBSS_NOREINI_FAST16(x) x

/******* FAST 32BIT *******/
/* uninitialized data, fast ram, 32bit */
#define RAM_SBSS_FAST32(x) x
 
/* uninitialized NoReIni data, fast ram, 32bit */
#define RAM_SBSS_NOREINI_FAST32(x) x

/***************************/
/******* SLOW **************/
/***************************/
/* uninitialized data, slow ram */
#define RAM_SBSS_SLOW(x) x
 
/* uninitialized NoReIni data, slow ram */
#define RAM_SBSS_NOREINI_SLOW(x) x

/******* SLOW 8BIT *******/
/* uninitialized data, slow ram, 8bit */
#define RAM_SBSS_SLOW8(x) x
 
/* uninitialized NoReIni data, slow ram, 8bit */
#define RAM_SBSS_NOREINI_SLOW8(x) x

/******* SLOW 16BIT *******/
/* uninitialized data, slow ram, 16bit */
#define RAM_SBSS_SLOW16(x) x
 
/* uninitialized NoReIni data, slow ram, 16bit */
#define RAM_SBSS_NOREINI_SLOW16(x) x

/******* SLOW 32BIT *******/
/* uninitialized data, slow ram, 32bit */
#define RAM_SBSS_SLOW32(x) x
 
/* uninitialized NoReIni data, slow ram, 32bit */
#define RAM_SBSS_NOREINI_SLOW32(x) x



/***********************************************************************/
/****************  initialized data ************************************/
/***********************************************************************/

/***************************/
/******* FAST **************/
/***************************/
/* initialized data, fast ram */
#define RAM_DATA_FAST(x) x
 
/* initialized NoReIni data, fast ram */
#define RAM_DATA_NOREINI_FAST(x) x

/******* FAST 8BIT *******/
/* initialized data, fast ram, 8bit */
#define RAM_DATA_FAST8(x) x
 
/* initialized NoReIni data, fast ram, 8bit */
#define RAM_DATA_NOREINI_FAST8(x) x

/******* FAST 16BIT *******/
/* initialized data, fast ram, 16bit */
#define RAM_DATA_FAST16(x) x
 
/* initialized NoReIni data, fast ram, 16bit */
#define RAM_DATA_NOREINI_FAST16(x) x

/******* FAST 32BIT *******/
/* initialized data, fast ram, 32bit */
#define RAM_DATA_FAST32(x) x
 
/* initialized NoReIni data, fast ram, 32bit */
#define RAM_DATA_NOREINI_FAST32(x) x

/***************************/
/******* SLOW **************/
/***************************/
/* initialized data, slow ram */
#define RAM_DATA_SLOW(x) x
 
/* initialized NoReIni data, slow ram */
#define RAM_DATA_NOREINI_SLOW(x) x

/******* SLOW 8BIT *******/
/* initialized data, slow ram, 8bit */
#define RAM_DATA_SLOW8(x) x
 
/* initialized NoReIni data, slow ram, 8bit */
#define RAM_DATA_NOREINI_SLOW8(x) x

/******* SLOW 16BIT *******/
/* initialized data, slow ram, 16bit */
#define RAM_DATA_SLOW16(x) x
 
/* initialized NoReIni data, slow ram, 16bit */
#define RAM_DATA_NOREINI_SLOW16(x) x

/******* SLOW 32BIT *******/
/* initialized data, slow ram, 32bit */
#define RAM_DATA_SLOW32(x) x
 
/* initialized NoReIni data, slow ram, 32bit */
#define RAM_DATA_NOREINI_SLOW32(x) x


/***********************************************************************/
/**************** const *************************************************/
/**********************************************************************/
#define CONST_FAST(x) x
#define CONST_SLOW(x) x

/**********************************************************************/
/**************** code **************************************************/
/**********************************************************************/
#define CODE_FAST(x)  x
#define CODE_NORM(x)  x
#define CODE_SLOW(x)  x
/****************  **************************************************/


/* for knock control */
#define RAM_SBSS_FAST_KNDET(x) x

#define RAM_SBSS_FAST_KNDET1(x) x


/****************** with alignment ********************************/
#define CATA(x,y,z) __attribute__ ((asection(x,y,z)))

/****************** uninitialized data ********************************/
/* uninitialized data, fast ram */
#define RAM_SBSS_FASTALIGN(x,al) x
/* uninitialized data, slow ram */
#define RAM_SBSS_SLOWALIGN(x,al) x

/****************  initialized data ************************************/
/* initialized data, fast ram */
#define RAM_DATA_FASTALIGN(x,al) x
/* initialized data, slow ram */
#define RAM_DATA_SLOWALIGN(x,al) x

/**************** const *************************************************/
#define CONST_FASTALIGN(x,al) x
#define CONST_SLOWALIGN(x,al) x

#endif

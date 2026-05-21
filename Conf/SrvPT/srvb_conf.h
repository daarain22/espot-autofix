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

#ifndef _SRVB_CONF_H
#define _SRVB_CONF_H



/*
 ***************************************************************************************************
 * Memory Configuration
 ***************************************************************************************************
 */

/* Macro for code location              */
/* Do not change these macros           */

#define SRVB_LOCATION_CACHED            1
#define SRVB_LOCATION_INLINE            2
#define SRVB_LOCATION_SPRAM             3

/* Defines for optimization switches */
/* Do not change these macros        */
#define SRVB_CFG_NOOPTIMIZATION       0
#define SRVB_CFG_TC27XX               1
#define SRVB_CFG_MPCCOMMON            2
#define SRVB_CFG_MPCCUT2              3

/**
    SRVB_CFG_OPTIMIZATION: definition of specific optimization 
    Values:     0  -  Assembler code is disabled 
                1  -  TC27xx assembler code is enabled
                2  -  MPCCommon assembler code is enabled
                3  -  MPCCut2 assembler code is enabled
*/
#define SRVB_CFG_OPTIMIZATION                                  SRVB_CFG_TC27XX

/* definition for services location configuration                                                 */
/* values:     SRVB_LOCATION_CACHED  -  this service can only be called                           */
/*                                      and is located to the cached segment (0x8*)               */
/*             SRVB_LOCATION_INLINE  -  this service will be inlined (and                         */
/*                                      there is no possibility for calling)                      */
/*             SRVB_LOCATION_SPRAM   -  this service can only be called                           */
/*                                      and is located to the SPRAM segment (0xD4)                */


/**************************************************************************************************/
/* TheMACRO for selecting the MULADD function speciic to JDP Z425 peripheral core		  */
/* The implementation was done using LSP instruction and this will not run in main core           */
/**************************************************************************************************/


#define SRVB_Z425_MULADD_S32S32S32_S32_LOCATION  SRVB_LOCATION_INLINE

/**************************************************************************************************/
/* New DGS-SRV services                                                                           */
/**************************************************************************************************/


/**************************************************************************************************/
/* Following services can be set to:                                                              */
/* SRVB_LOCATION_CACHED, SRVB_LOCATION_INLINE or SRVB_LOCATION_SPRAM                              */
/**************************************************************************************************/




#define SRVB_AVERAGESLIDING_S16_LOCATION         SRVB_LOCATION_INLINE
#define SRVB_AVERAGESLIDING_S32_LOCATION         SRVB_LOCATION_INLINE

#define SRVB_COUNTERU16SET_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_COUNTERU32SET_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_COUNTERU8SET_LOCATION               SRVB_LOCATION_INLINE

#define SRVB_DIV_U64S32_S32_LOCATION             SRVB_LOCATION_CACHED
#define SRVB_DIV_U64S32_U32_LOCATION             SRVB_LOCATION_CACHED
#define SRVB_DIV_U64U32_S32_LOCATION             SRVB_LOCATION_CACHED
#define SRVB_DIV_U64U32_U32_LOCATION             SRVB_LOCATION_CACHED

#define SRVB_MEMCOPYU16_LOCATION                 SRVB_LOCATION_CACHED
#define SRVB_MEMCOPYU32_LOCATION                 SRVB_LOCATION_CACHED
#define SRVB_MEMCOPYU8_LOCATION                  SRVB_LOCATION_CACHED
#define SRVB_MEMFILLU16_LOCATION                 SRVB_LOCATION_CACHED
#define SRVB_MEMFILLU32_LOCATION                 SRVB_LOCATION_CACHED
#define SRVB_MEMFILLU8_LOCATION                  SRVB_LOCATION_CACHED
#define SRVB_MEMSWAPU16_B_LOCATION               SRVB_LOCATION_CACHED
#define SRVB_MEMSWAPU32_B_LOCATION               SRVB_LOCATION_CACHED
#define SRVB_MEMSWAPU8_B_LOCATION                SRVB_LOCATION_CACHED


#define SRVB_MULADD_S32S32S32_S16_LOCATION       SRVB_LOCATION_INLINE
#define SRVB_MULADD_S32S32S32_S32_LOCATION       SRVB_LOCATION_INLINE
#define SRVB_MULADD_U32U32U32_U16_LOCATION       SRVB_LOCATION_INLINE
#define SRVB_MULADD_U32U32U32_U32_LOCATION       SRVB_LOCATION_INLINE


#define SRVB_PARITYEVEN_S32_B_LOCATION           SRVB_LOCATION_INLINE
#define SRVB_PARITYEVEN_U32_B_LOCATION           SRVB_LOCATION_INLINE
#define SRVB_PARITYODD_S32_B_LOCATION            SRVB_LOCATION_INLINE
#define SRVB_PARITYODD_U32_B_LOCATION            SRVB_LOCATION_INLINE

#define SRVB_SWITCHHYSTLRE_U32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLER_U32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLREI_U32_B_LOCATION       SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLERI_U32_B_LOCATION       SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLED_U32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLDE_U32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTDER_U32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTDRE_U32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLRE_S32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLER_S32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLREI_S32_B_LOCATION       SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLERI_S32_B_LOCATION       SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLED_S32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTLDE_S32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTDER_S32_B_LOCATION        SRVB_LOCATION_CACHED
#define SRVB_SWITCHHYSTDRE_S32_B_LOCATION        SRVB_LOCATION_CACHED

/**************************************************************************************************/
/* Following services can be set to: SRVB_LOCATION_CACHED or SRVB_LOCATION_SPRAM                  */
/**************************************************************************************************/

#define SRVB_RAINFLOWCOUNTER_S32_B_LOCATION      SRVB_LOCATION_CACHED

/**************************************************************************************************/
/* Following services can be set to: SRVB_LOCATION_INLINE                                         */
/**************************************************************************************************/

#define SRVB_BITPOSLSBU32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_BITPOSMSBU32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_LEADINGONES_U32_S32_LOCATION        SRVB_LOCATION_INLINE
#define SRVB_LEADINGSIGNS_S32_S32_LOCATION       SRVB_LOCATION_INLINE
#define SRVB_LEADINGZEROS_U32_S32_LOCATION       SRVB_LOCATION_INLINE
#define SRVB_MOD_S32S32_S16_LOCATION             SRVB_LOCATION_INLINE

#define SRVB_MOD_S32S32_S8_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_MOD_U32U32_U16_LOCATION             SRVB_LOCATION_INLINE

#define SRVB_MOD_U32U32_U8_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_NEG_S32_S16_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_NEG_S32_S32_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_NEG_S32_S8_LOCATION                 SRVB_LOCATION_INLINE
#define SRVB_NEG_S32_U16_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_NEG_S32_U32_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_NEG_S32_U8_LOCATION                 SRVB_LOCATION_INLINE
#define SRVB_NEG_U32_S16_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_NEG_U32_S32_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_NEG_U32_S8_LOCATION                 SRVB_LOCATION_INLINE
#define SRVB_PUTBITFIELDU16_LOCATION             SRVB_LOCATION_INLINE
#define SRVB_PUTBITFIELDU32_LOCATION             SRVB_LOCATION_INLINE
#define SRVB_PUTBITFIELDU8_LOCATION              SRVB_LOCATION_INLINE



#define SRVB_TYPELIMITER_S32_S16_LOCATION        SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_S32_S8_LOCATION         SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_S32_U16_LOCATION        SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_S32_U32_LOCATION        SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_S32_U8_LOCATION         SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_U32_S16_LOCATION        SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_U32_S32_LOCATION        SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_U32_S8_LOCATION         SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_U32_U16_LOCATION        SRVB_LOCATION_INLINE
#define SRVB_TYPELIMITER_U32_U8_LOCATION         SRVB_LOCATION_INLINE


/**************************************************************************************************/
/* Old services (will be not part of DGS-SRV, only in adapter)                                    */
/**************************************************************************************************/

#define SRVB_ADAPTER_LOCATION                    SRVB_LOCATION_INLINE

#define SRVB_DIFFHWTMRS16_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_DIFFHWTMRS32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_DIFFSWTMR100MSU8_LOCATION           SRVB_LOCATION_INLINE
#define SRVB_DIFFSWTMR10MSU8_LOCATION            SRVB_LOCATION_INLINE
#define SRVB_DIFFSWTMRS16_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_DIFFSWTMRS32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_GETHWTMRS16_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_GETHWTMRS32_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_GETSWTMR100MSU8_LOCATION            SRVB_LOCATION_INLINE
#define SRVB_GETSWTMR10MSU8_LOCATION             SRVB_LOCATION_INLINE
#define SRVB_GETSWTMRS16_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_GETSWTMRS32_LOCATION                SRVB_LOCATION_INLINE
#define SRVB_STARTHWTMRS16_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_STARTHWTMRS32_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_STARTSWTMR100MSU8_LOCATION          SRVB_LOCATION_INLINE
#define SRVB_STARTSWTMR10MSU8_LOCATION           SRVB_LOCATION_INLINE
#define SRVB_STARTSWTMRS16_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_STARTSWTMRS32_LOCATION              SRVB_LOCATION_INLINE
#define SRVB_STOPHWTMRS16_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_STOPHWTMRS32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_STOPSWTMR100MSU8_LOCATION           SRVB_LOCATION_INLINE
#define SRVB_STOPSWTMR10MSU8_LOCATION            SRVB_LOCATION_INLINE
#define SRVB_STOPSWTMRS16_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_STOPSWTMRS32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_TESTHWTMRS16_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_TESTHWTMRS32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_TESTSWTMR100MSU8_LOCATION           SRVB_LOCATION_INLINE
#define SRVB_TESTSWTMR10MSU8_LOCATION            SRVB_LOCATION_INLINE
#define SRVB_TESTSWTMRS16_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_TESTSWTMRS32_LOCATION               SRVB_LOCATION_INLINE
#define SRVB_SWTMRINC10MSINI_LOCATION            SRVB_LOCATION_CACHED
#define SRVB_SWTMRINC10MSPROC_LOCATION           SRVB_LOCATION_CACHED
#define SRVB_MULSHRIGHT16_LOCATION               SRVB_LOCATION_CACHED
#define SRVB_MULSHRIGHT32_LOCATION               SRVB_LOCATION_CACHED


/* SRVB_CONF_H */
#endif

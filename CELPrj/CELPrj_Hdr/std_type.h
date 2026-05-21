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

/***********************************
Notes:          Changes to this file are only
                allowed after consulting all
                involved persons/departments.


 Responsible:   Chitra N (RBEI/EES3)
                Ciosinski Krzysztof (DGS-EC/ESA4);
                Daemmrich Uwe (DGS-EC/ESG3); 
                Ernst Jonas (DGS-EC/ESE5); 
                Hummel Peter (DGS-EC/ESA4); 
                Lu Kang (DGS-EC/ESC3); 
                Moser Lars (DGS-EC/ESG5); 
                Preiser Gerhard (CDG-SMT/EMT2);  
                Stuerzl Volker (DGS-EC/ESB2); 
                Troyer Juergen (DGS-EC/ESS2); 
                CCB: DGS-Coding Board

 History:
 --------

who     when        Version	         Accepted by
-------------------------------------------------------------------------------
Chitra  2013-06-26  30000.2.0; 0        DGS-Coding Board 2013-06-27

*/


#ifndef _STD_TYPE_H
#define _STD_TYPE_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Std_Types.h"



/*-------------------------------------------------------------------------------------------------
 *    Defines
 *-------------------------------------------------------------------------------------------------
 */

/* FALSE is defined in "Platform_Types.h"            */
/* Redefine TRUE because of different old definition */
#undef  TRUE
#define TRUE            (1>0)             /*#define TRUE            (!FALSE)    ------->changed as per MISRA C:2012 bosch connect page by SMB5COB:03-12-2014*/

#undef  FALSE				  /*added newly  as per MISRA C:2012 bosch connect page by SMB5COB:03-12-2014*/
#define FALSE           (1<0)		  /*added newly  as per MISRA C:2012 bosch connect page by SMB5COB:03-12-2014*/

#define VALID           (0)
#define NOT_VALID       (!VALID)

/* NULL pointer */
#ifndef NULL
#define NULL            ((void *)0)	   /*#define NULL        0     ------->changed as per MISRA C:2012 bosch connect page by SMB5COB:03-12-2014*/
#endif

/* limits of data types */
#define MAXUINT8        (0xff)
#define MINUINT8        (0x0)
#define MAXSINT8        (0x7f)
#define MINSINT8        (-(MAXSINT8) - 1)
#define MAXUINT16       (0xffff)
#define MINUINT16       (0x0)
#define MAXSINT16       (0x7fff)
#define MINSINT16       (-(MAXSINT16) - 1)
#define MAXUINT32       (0xfffffffful)
#define MINUINT32       (0x0ul)
#define MAXSINT32       (0x7fffffffl)
#define MINSINT32       (-(MAXSINT32) - 1l)
#define MAXREAL32       (3.40282347E38F)
#define MINREAL32       (1.17549435E-38F)
#define MAXREAL64       (1.7976931348623157E308)
#define MINREAL64       (2.2250738585072016E-308)

/* compatibility defines for not UBK conform software: ASCET */
/* these defines should be removed as fast as possible */
#define UINT8_MAX       MAXUINT8
#define UINT8_MIN       MINUINT8
#define SINT8_MAX       MAXSINT8
#define SINT8_MIN       MINSINT8
#define UINT16_MAX      MAXUINT16
#define UINT16_MIN      MINUINT16
#define SINT16_MAX      MAXSINT16
#define SINT16_MIN      MINSINT16
#define UINT32_MAX      MAXUINT32
#define UINT32_MIN      MINUINT32
#define SINT32_MAX      MAXSINT32
#define SINT32_MIN      MINSINT32


/*---------------------Start Merge---------------------------------
  Merged from stddefme.h file without any modification  
 ------------------------------------------------------*/
#define     MAXBYTE         ((uint8)(0xFFu))        
#define     MINBYTE         ((uint8)(0x00u))        

#define     MAXINT8         ((sint8)( 127))        
#define     MININT8         ((sint8)(-128))        

#define     MAXWORD         ((uint16)(0xFFFFu))     
#define     MINWORD         ((uint16)(0x0000u))     

#define     MAXINT16        ((sint16)( 32767))      
#define     MININT16        ((sint16)(-32768))      

#define     MAXLWORD        ((uint32)(0xFFFFFFFFul))
#define     MINLWORD        ((uint32)(0x00000000ul))

#define     MAXINT32        ((sint32)(0x7FFFFFFFl)) 
#define     MININT32        ((sint32)(0x80000000l)) 


#define     MAXBYTE_PRE     0xFFu
#define     MINBYTE_PRE     0

#define     MAXINT8_PRE     127
#define     MININT8_PRE     -128

#define     MAXWORD_PRE     0xFFFFu
#define     MINWORD_PRE     0

#define     MAXINT16_PRE    32767
#define     MININT16_PRE    -32768

#define     MAXLWORD_PRE    0xFFFFFFFFul
#define     MINLWORD_PRE    0

#define     MAXINT32_PRE    0x7FFFFFFFl
#define     MININT32_PRE    0x80000000l

/* C-definition ME7/9:      ME17:   */
#define         Byte        uint8
#define         Int8        sint8
#define         Word        uint16
#define         Int16       sint16
#define         LWord       uint32
#define         Int32       sint32

/*--------------------End Merge----------------------------------*/

#define b_BBasT         uint8
#define w_BBasT         uint16
#define l_BBasT         uint32

#define b_MASK          (uint8)0xFFu
#define w_MASK          (uint16)0xFFFFu
#define l_MASK          (uint32)0xFFFFFFFFul

/* definition of bit masks */
#define MBIT0           (0x00000001)
#define MBIT1           (0x00000002)
#define MBIT2           (0x00000004)
#define MBIT3           (0x00000008)
#define MBIT4           (0x00000010)
#define MBIT5           (0x00000020)
#define MBIT6           (0x00000040)
#define MBIT7           (0x00000080)
#define MBIT8           (0x00000100)
#define MBIT9           (0x00000200)
#define MBITA           (0x00000400)
#define MBITB           (0x00000800)
#define MBITC           (0x00001000)
#define MBITD           (0x00002000)
#define MBITE           (0x00004000)
#define MBITF           (0x00008000)
#define MBIT10          (0x00010000)
#define MBIT11          (0x00020000)
#define MBIT12          (0x00040000)
#define MBIT13          (0x00080000)
#define MBIT14          (0x00100000)
#define MBIT15          (0x00200000)
#define MBIT16          (0x00400000)
#define MBIT17          (0x00800000)
#define MBIT18          (0x01000000)
#define MBIT19          (0x02000000)
#define MBIT1A          (0x04000000)
#define MBIT1B          (0x08000000)
#define MBIT1C          (0x10000000)
#define MBIT1D          (0x20000000)
#define MBIT1E          (0x40000000)
#define MBIT1F          (0x80000000)


/*-------------------------------------------------------------------------------------------------
 *    Type definitions
 *-------------------------------------------------------------------------------------------------
 */
 
 #if !defined(_C166)
    /* tasking compiler uses bit type */
    typedef unsigned char  bit;
 #endif


/*typedef unsigned char  bool;*/
typedef _Bool bool;    /*typedef unsigned char  bool;     ------->changed as per MISRA C:2012 bosch connect page by SMB5COB:03-12-2014*/
typedef unsigned char  bit8;
typedef unsigned short bit16;
typedef unsigned long  bit32;

typedef unsigned int   uint;
typedef signed int     sint;
typedef double         real;

typedef float          real32;
typedef double         real64;

/*-------------------------------------------------
  Type definition                                
  sint16u                                        
---------------------------------------------------*/
 
typedef struct
{
  #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
   sint8 h;
   uint8 l;
  #else
   uint8 l;
   sint8 h;
  #endif
} sint16s;
/* MISRA RULE 18.4 VIOLATION: a union is useful here to save ressources */
typedef union
{
   sint16    s16;
   sint16s   s16s;
} sint16u;

/*--------------------------------------------------
  Type definition                                
  uint16u                                        
-----------------------------------------------------*/
typedef struct
{
  #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
   uint8 h;
   uint8 l;
  #else
   uint8 l;
   uint8 h;
  #endif
} uint16s;
/* MISRA RULE 18.4 VIOLATION: a union is useful here to save ressources */
typedef union
{
   uint16    u16;
   uint16s   u16s;
} uint16u;
 /*---------------------Start Merge---------------------------------
   Merged from stddefme.h file without any modification  
   Type definition                                
   Wrd                                            
   Obsolete                       
 ------------------------------------------------------*/
/* Endianesss will be automatically selected 
    via uint16s structure */
typedef  uint16s Wrd1;

typedef union
{
    Word    wrd;      
    Wrd1    byt;      
} Wrd;                

/*-------------End Merge------------------------------*/
/*---------------------------------------------------
   Type definition                                
   sint32u                                        
------------------------------------------------------*/

typedef struct
{
  #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
   sint16 h;
   uint16 l;
  #else
   uint16 l;
   sint16 h;
  #endif
} sint32s;
/* MISRA RULE 18.4 VIOLATION: a union is useful here to save ressources */
typedef union
{
   sint32    s32;
   sint32s   s32s;
} sint32u;
/*-------------------Start Merge-----------------------------------
  Type definition                                
  LInt                                           
  Merged from stddefme.h without any change                        
  Obsolete                                      
------------------------------------------------------------------*/

/* Endianesss will be automatically selected 
    via sint32s structure */
typedef sint32s SWrd; 
    
    typedef union
    {
        Int32   lng;
        #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
            struct
            {
                Int16   h;  /* sint16  */
                Word    l;  /* uint16  */
            } wrd;
        #else
            struct
            {
                Word    l; /* uint16  */
                Int16   h; /* sint16  */

            } wrd;
        #endif
    } LInt;                /* sint32s */

    typedef struct
    {
        #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
            sint8   hh;
            uint8   hl;
            uint8   lh;
            uint8   ll;        
        #else
            uint8   ll;
            uint8   lh;
            uint8   hl;
            sint8   hh;
        #endif
    } SLng;

    typedef union
    {
        sint32          lng;
        SWrd            wrd;
        SLng            byt;
    } LIntByt;

/*-------------------End Merge-----------------------------------*/    
/* ----------------------------------------------------------------
    Type definition
	uint32u 
--------------------------------------------------------------------*/
typedef struct
{
  #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
   uint16 h;
   uint16 l;
  #else
   uint16 l;
   uint16 h;
  #endif
} uint32s;
/* MISRA RULE 18.4 VIOLATION: a union is useful here to save ressources */
typedef union
{
   uint32    u32;
   uint32s   u32s;
} uint32u;

/*----------------------Start Merge--------------------------------
  Merged from stddefme.h file without any modification  
------------------------------------------------------*/

/* Endianesss will be automatically selected 
    via uint32s structure */
typedef  uint32s LWrd1;

typedef union
{
   LWord    lng;
   LWrd1    wrd;
}LWrd;


typedef struct
{
    #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
        Byte    hh;
        Byte    hl;
        Byte    lh;
        Byte    ll;
    #else
        Byte    ll;
        Byte    lh;
        Byte    hl;
        Byte    hh;
    #endif

} Lng;

typedef union
{
    LWord   lng;
    LWrd1   wrd;
    Lng     byt;
} LWrdByt;
/*----------------------End Merge--------------------------------*/

/******************************************/
        typedef unsigned long long uint64;
        typedef signed long long   sint64;

    /******************************************/
/*----------------------------------------------------------------
  Type definition
  sint64u
-------------------------------------------------------------------*/
    typedef struct
    {
      #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
       sint32 h;
       uint32 l;
      #else
       uint32 l;
       sint32 h;
      #endif
    } sint64s;
/* MISRA RULE 18.4 VIOLATION: a union is useful here to save ressources */
    typedef union
    {
       sint64    s64;
       sint64s   s64s;
    } sint64u;

    /******************************************/
/*------------------------------------------------------------------
  Type definition
  uint64u 
---------------------------------------------------------------------*/
    typedef struct
    {
      #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
       uint32 h;
       uint32 l;
      #else
       uint32 l;
       uint32 h;
      #endif
    } uint64s;
/* MISRA RULE 18.4 VIOLATION: a union is useful here to save ressources */
    typedef union
    {
       uint64    u64;
       uint64s   u64s;
    } uint64u;




#endif /* _STD_TYPE_H */

/*************************************************************************************************/

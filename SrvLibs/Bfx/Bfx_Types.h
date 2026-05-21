/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Bfx$
 * $Class_____:H$
 * $Name______:Bfx_Types$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef BFX_TYPES_H
#define BFX_TYPES_H


/*
 **********************************************************************************************************************
 * Hash defines, symbols
 **********************************************************************************************************************
 */

#define BFX_MAXUINT8        (0xff)
#define BFX_MAXUINT8_U      (0xffu)
#define BFX_MINUINT8        (0x0)
#define BFX_MAXSINT8        (0x7f)
#define BFX_MINSINT8        (-(BFX_MAXSINT8) - 1)
#define BFX_MAXUINT16       (0xffff)
#define BFX_MAXUINT16_U     (0xffffu)
#define BFX_MINUINT16       (0x0)
#define BFX_MAXSINT16       (0x7fff)
#define BFX_MINSINT16       (-(BFX_MAXSINT16) - 1)
#define BFX_MAXUINT32       (0xffffffffL)
#define BFX_MAXUINT32_U     (0xffffffffuL)
#define BFX_MINUINT32       (0x0uL)
#define BFX_MAXSINT32       (0x7fffffffL)
#define BFX_MAXSINT32_U     (0x7fffffffuL)
#define BFX_MINSINT32       (-(BFX_MAXSINT32)-1L)


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.0.0; 0     01.02.2015 MRE1COB
 *   U,L Sufix
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Bit Handling Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Bit Handling Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Bfx_Types$
 **********************************************************************************************************************
</BASDKey>*/

/* BFX_TYPES_H */
#endif

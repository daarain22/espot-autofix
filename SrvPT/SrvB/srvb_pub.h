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

#ifndef _SRVB_PUB_H
#define _SRVB_PUB_H

/**
 ***********************************************************************************************************************
 * \moduledescription
 *                        Basic service library.
 *                        Temporary maintained before deletion of file as sson as  all users
 *                        complained with new header file concept.
 *
 * \scope             API
 *
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 * defines
 ***********************************************************************************************************************
 */

/* limitatations of 64 bit variables   */
#define SRVB_MAXSINT64      ((sint64) (0x7FFFFFFFFFFFFFFF))
#define SRVB_MINSINT64      ((sint64) (0x8000000000000000))
#define SRVB_MAXUINT64      ((uint64) (0xFFFFFFFFFFFFFFFF))
#define SRVB_MINUINT64      ((uint64) (0x0000000000000000))


/* absolute values of signed variables */
/* casted as uint variables            */
#define SRVB_ABS_MAXSINT64  ((uint64) (0x7FFFFFFFFFFFFFFF))
#define SRVB_ABS_MINSINT64  ((uint64) (0x8000000000000000))
#define SRVB_ABS_MAXSINT32  ((uint32) (0x7FFFFFFF))
#define SRVB_ABS_MINSINT32  ((uint32) (0x80000000))
#define SRVB_ABS_MAXSINT16  ((uint16) (0x7FFF))
#define SRVB_ABS_MINSINT16  ((uint16) (0x8000))
#define SRVB_ABS_MAXSINT8   ((uint8)  (0x7F))
#define SRVB_ABS_MINSINT8   ((uint8)  (0x80))


/*
 ***********************************************************************************************************************
 * type defs and enums
 ***********************************************************************************************************************
 */






/* _SRVB_PUB_H */
#endif

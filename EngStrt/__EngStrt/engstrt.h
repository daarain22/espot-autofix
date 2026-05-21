
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 * $FDEF______:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 ***************************************************************************************************
 * 
 * hand-written header
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef _ENGSTRT_H
#define _ENGSTRT_H

/*--------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------
 */

/************************************************************************************************* 

05July2010 DGS-EC/ESG2-Reinle                                                                 
this file is left empty but needed by modules generated with ASCET-SD 

(V5.2.2 RB-DGS 2.2, Codegenerator: ASCET-SE-RBPT V5.7.12, Target: Generic:MEDC17 [V5.7.12])

This target generates a lot of headers:



*.c includes *_inf.h which includes this file (engstrt.h), *_inl.h and the files *_dat.h and *_msg.h
which are generated during make. 
Additionally, code generator generates a file *_pub.h which contains procedure prototypes and other
defines to be passed to other packages. It is meant to include this _pub.h here (in engstrt.h).

Problems:
			1) engstrt.h has to be maintained manually
			2) variants (COND / USAGECONDITONSYS-Attributes ) are difficult to handle

==> because all information that is to be passed to other modules is passed via PAVAST-Module, no
other package needs to include this header engstrt.h. It is left empty, and *_pub.h is included into
the respective *.c file by including it in ASCET via 


				"Codegeneration / edit component specific header"

mechanism!

**************************************************************************************************/


#endif										/* end "ifndef _ENGSTRT_H" */


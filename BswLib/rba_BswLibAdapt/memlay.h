/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_MemLay$
 * $Class_____:H$
 * $Name______:memlay$
 * $Variant___:AR40.1.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef MEMLAY_H_
#define MEMLAY_H_

#include"rba_MemLay.h"

#define MEMLAY_USE_FORCE_INLINE    RBA_MEMLAY_USE_FORCE_INLINE
#define MEMLAY_USE_ENVRAM          RBA_MEMLAY_USE_ENVRAM
#define MEMLAY_USE_PROTRAM         RBA_MEMLAY_USE_PROTRAM1
#define MEMLAY_USE_LABEL           RBA_MEMLAY_USE_LABEL
#define MEMLAY_USE_SPRAM_CODE      RBA_MEMLAY_USE_PRAM_CODE

#define MEMLAY_USE_RAM_A32768      RBA_MEMLAY_USE_RAM_A32768
#define MEMLAY_USE_RAM_A16384      RBA_MEMLAY_USE_RAM_A16384
#define MEMLAY_USE_RAM_A8192       RBA_MEMLAY_USE_RAM_A8192
#define MEMLAY_USE_RAM_A4096       RBA_MEMLAY_USE_RAM_A4096
#define MEMLAY_USE_RAM_A2048       RBA_MEMLAY_USE_RAM_A2048
#define MEMLAY_USE_RAM_A1024       RBA_MEMLAY_USE_RAM_A1024
#define MEMLAY_USE_RAM_A512        RBA_MEMLAY_USE_RAM_A512
#define MEMLAY_USE_RAM_A256        RBA_MEMLAY_USE_RAM_A256
#define MEMLAY_USE_RAM_A128        RBA_MEMLAY_USE_RAM_A128
#define MEMLAY_USE_RAM_A64         RBA_MEMLAY_USE_RAM_A64
#define MEMLAY_USE_RAM_A32         RBA_MEMLAY_USE_RAM_A32
#define MEMLAY_USE_RAM_A16         RBA_MEMLAY_USE_RAM_A16
#define MEMLAY_USE_RAM_A8          RBA_MEMLAY_USE_RAM_A8
#define MEMLAY_USE_RAM_A4          RBA_MEMLAY_USE_RAM_A4
#define MEMLAY_USE_RAM_A2          RBA_MEMLAY_USE_RAM_A2
#define MEMLAY_USE_RAM_A1          RBA_MEMLAY_USE_RAM_A1

#define MEMLAY_USE_RAM_DMA_BUFFER  RBA_MEMLAY_USE_RAM_DMA_BUFFER

/* Code ASW 0 */
#define MEMLAY_USE_ASW_0(fct)                       fct __attribute__ ((asection(".text.asw0","f=ax")))
/* for monitoring */
#define MEMLAY_USE_MO_CHCCODE(fct)                   fct __attribute__ ((asection(".Mo_CodeCyclicCheck","f=ax")))
#define MEMLAY_USE_MO_CODE(fct)                      fct __attribute__ ((asection(".Mo_CodeNoCyclicCheck","f=ax")))
#if (__GNUC__ >= 4)
#define MEMLAY_USE_MOF_CPLRAM(typ, var)         typ var __attribute__ ((asection(".bss.Mo_RamCpl","f=awB")))
#define MEMLAY_USE_MOF_RAM(typ, var)            typ var __attribute__ ((asection(".bss.Mo_RamCyclicCheck","f=awB")))
#define MEMLAY_USE_MOF_TMPRAM(typ, var)         typ var __attribute__ ((asection(".bss.Mo_RamTmp","f=awB")))
#else
#define MEMLAY_USE_MOF_CPLRAM(typ, var)         typ var __attribute__ ((asection(".bss.Mo_RamCpl","f=aw")))
#define MEMLAY_USE_MOF_RAM(typ, var)            typ var __attribute__ ((asection(".bss.Mo_RamCyclicCheck","f=aw")))
#define MEMLAY_USE_MOF_TMPRAM(typ, var)         typ var __attribute__ ((asection(".bss.Mo_RamTmp","f=aw")))
#endif

#endif /* MEMLAY_H_ */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.1.0.0; 0     25.06.2013 JWI2SI
*   changes after review
* 
* AR40.0.4.0; 2     29.10.2012 JWI2SI
*   git 26.10.2012
* 
* AR40.0.4.0; 1     01.10.2012 JWI2SI
*   git 01.10.2012
* 
* AR40.0.4.0; 0     03.09.2012 JWI2SI
*   git 03.09.2012
* 
* AR40.0.2.0; 3     11.05.2012 JWI2SI
*   git 10.05.2012
* 
* AR40.0.2.0; 2     21.03.2012 JWI2SI
*   PreRelease git 21.03.2012
* 
* AR40.0.2.0; 1     01.03.2012 JWI2SI
*   git 01.03.2012
* 
* AR40.0.2.0; 0     06.02.2012 JWI2SI
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/

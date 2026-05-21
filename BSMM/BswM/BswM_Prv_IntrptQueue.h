/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:H$
 * $Name______:BswM_Prv_IntrptQueue$
 * $Variant___:AR40.7.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_INTRPTQUEUE_H
#define BSWM_INTRPTQUEUE_H

#include "Std_Types.h"

/* Structure definition for the interrupt data buffer */
/* The interrupt data buffer holds the following information */
typedef struct {
    uint8  RequestType_u8;   /* the type of the mode request */
    uint16 SourceIndex_u16;  /* the appropriate source index of the mode request */
    uint16 Mode_u16;         /* the mode element to be stored in the queue */
} BswM_Prv_IntrptQueueBuf_tst;

/* Structure definition for the interrupt buffer information */
/* The head and tail indexes for the interrupt queue  */
typedef struct {
    sint8 HeadIndex_s8;   /* points to the first element */
    sint8 TailIndex_s8;  /* points to the last element */
} BswM_Prv_IntrptQueueInfo_tst;



#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Queue In function to store the information of the mode in to interrupt data buffer. */
extern FUNC(void, BSWM_CODE) BswM_Prv_IntrptQueueIn
(
    VAR(uint8, AUTOMATIC) requestType_u8,
    VAR(uint16, AUTOMATIC) sourceIndex_u16,
    VAR(uint16, AUTOMATIC) mode_u16
);
/* Queue Out function to pop out the information of the mode from interrupt data buffer. */
extern FUNC(Std_ReturnType, BSWM_CODE) BswM_Prv_IntrptQueueOut
(
    P2VAR(uint8, AUTOMATIC, BSWM_APPL_DATA) requestType_pu8,
    P2VAR(uint16, AUTOMATIC, BSWM_APPL_DATA) sourceIndex_pu16,
    P2VAR(uint16, AUTOMATIC, BSWM_APPL_DATA)  mode_pu16
);
/* Queue Size function to determine the size of interrupt data buffer. */
extern FUNC(uint8, BSWM_CODE) BswM_Prv_IntrptQueueSize
(
    void
);

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /* BSWM_RB_INTRPTQUEUE_MAXSIZE */

#endif /* BSWM_INTRPTQUEUE_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.7.0.0; 0     17.10.2014 PMR1KOR
 *   CSCRM00709553:Compilation for empty configuration
 * 
 * AR40.6.0.0; 1     06.06.2014 PMR1KOR
 *   CSCRM00631842: To Do points
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   CSCRM00627438: Support for SplitBSW
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_Prv_IntrptQueue$
 **********************************************************************************************************************
</BASDKey>
*/

/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Cal$
 * $Class_____:C$
 * $Name______:Cal$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
*********************************************************************************************************
</BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Cal.h"
#include "Cpl.h"

#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
/**
 **********************************************************************************************************************
 * Cal_InitServiceActivity
 *
 * Function to initialize the state in the context buffer
 *
 * \param    contextBuffer - pointer to context buffer
 * \retval   void
 **********************************************************************************************************************
*/
void Cal_InitServiceActivity(Cal_AlignType* contextBuffer)
{
	*contextBuffer = CAL_SERVICE_IDLE;
}


/**
 **********************************************************************************************************************
 * Function to initialize the context buffer with the given data
 *
 * \param    contextBuffer   pointer to context buffer
 * \param    cfgId           defines which context buffer is initialized
 * \param    dataPtr         pointer to the data
 * \param    dataLength      data length
 **********************************************************************************************************************
*/
void Cal_InitContext(Cal_AlignType* contextBuffer, Cal_ConfigIdType cfgId, const uint8* dataPtr, uint8 dataLength)
{
    uint8_least  i;


   *contextBuffer = CAL_SERVICE_IDLE;

   if (cfgId < CPL_SIGNATURE_CONFIGS)
    {
        /* MISRA RULE 11.4 VIOLATION: linked interfaces have identical memory layout */
        Sig_Cal_privVerifyCtx_st *ctxprivSig = (Sig_Cal_privVerifyCtx_st*)(&contextBuffer[CAL_POS_PRIV_CTX]);

        if (dataLength <= rba_BCL_Hash_Cal_MAX_DIGEST_LEN)
		{
			/* initialize private context of signature service */
			for (i = 0; i < dataLength; i++)
			{
				ctxprivSig->hash_pau8[i] = *dataPtr;
				dataPtr++;
			}
			ctxprivSig->hash_length_u8 = dataLength;
		}
		else
		{
			ctxprivSig->hash_length_u8 = 0;
		}
    }
}


/**
 **********************************************************************************************************************
 * Function to check if the service update function must be called again
 *
 * \param    contextBuffer  pointer to context buffer
 * \return   Result of the function call:
 *                          - TRUE: service must be called again
 *                          - FALSE: processing of the service is finished
 **********************************************************************************************************************
*/
boolean Cal_ServiceCallAgain(const Cal_AlignType* contextBuffer)
{
     boolean   state = FALSE;


     if (contextBuffer[0] == CAL_SERVICE_AGAIN)
     {
         state = TRUE;
     }
     return (state);
}


#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"


/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL.
 *   Cal release AR40.6.0.0.
 * 
 * AR40.4.2.0; 0     31.03.2014 SSL2ABT
 *   Project Provision for project Parkpilot GM O1SL
 * 
 * AR40.4.1.0; 2     03.03.2014 SSL2ABT
 *   Fixes after review
 * 
 * AR40.4.1.0; 1     28.02.2014 SSL2ABT
 *   Fixes after review
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * AR40.3.1.0; 1     04.10.2013 WWA2ABT
 *   corrections for comments, syntax and warnings
 * 
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
 * 
 * AR40.2.0.0; 0     06.11.2012 SW84FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/

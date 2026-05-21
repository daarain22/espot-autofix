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
* $Namespace_:\Comp\Fee$
* $Class_____:H$
* $Name______:Fee_Cbk$
* $Variant___:AR40.0.4.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef  FEE_CBK_H_
#define  FEE_CBK_H_

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FEE
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 ****************************************************************************************************
 * Includes
 ****************************************************************************************************
 */


/*
 ****************************************************************************************************
 * Global Function Declarations
 ****************************************************************************************************
 */

/*******************************************************************************
** Syntax : void Fee_JobEndNotification(void)                                 **
**                                                                            **
** Service ID: 16                                                             **
**                                                                            **
** Sync/Async:  Synchronous                                                   **
**                                                                            **
** Reentrancy:  Non reentrant                                                 **
**                                                                            **
** Parameters (in) :  None                                                    **
**                                                                            **
** Parameters (out):  None                                                    **
**                                                                            **
** Return value    :  None                                                    **
**                                                                            **
** Description : FEE051: This routine shall be called by the underlying flash **
** driver to report the successful end of an asynchronous operation.          **
*******************************************************************************/
//#if (FEE_POLLING_MODE == FALSE)
//extern FUNC(void ,FEE_CODE) Fee_JobEndNotification (void);
//#else
//extern FUNC(void ,FEE_CODE) Fee_SwitchJobEndNotification (void);
//#define Fee_JobEndNotification()
//#endif

#if (FEE_POLLING_MODE == TRUE)
extern FUNC(void, FEE_CODE) Fee_SwitchJobEndNotification (void);
#endif

/*******************************************************************************
** Syntax : void Fee_JobErrorNotification(void)                               **
**                                                                            **
** Service ID: 17                                                             **
**                                                                            **
** Sync/Async:  Synchronous                                                   **
**                                                                            **
** Reentrancy:  Non reentrant                                                 **
**                                                                            **
** Parameters (in) :  None                                                    **
**                                                                            **
** Parameters (out):  None                                                    **
**                                                                            **
** Return value    :  None                                                    **
**                                                                            **
** Description : FEE053: This routine shall be called by the underlying flash **
** driver to report the failure of an asynchronous operation.                 **
*******************************************************************************/
//#if (FEE_POLLING_MODE == FALSE)
//extern FUNC(void ,FEE_CODE) Fee_JobErrorNotification (void);
//#else
//extern FUNC(void ,FEE_CODE) Fee_SwitchJobErrorNotification (void);
//#define Fee_JobErrorNotification()
//#endif

#if (FEE_POLLING_MODE == TRUE)
extern FUNC(void, FEE_CODE) Fee_SwitchJobErrorNotification (void);
#endif

#endif  /* FEE_CBK_H_ */


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/

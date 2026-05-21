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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

 /**
 *********************************************************************
 * \moduledescription
 *     Automatically generated header for structural component SSwtS
 *
 * \scope
 *********************************************************************
 */

#ifndef _SSWTS_AUTO_CONF_H                              /* protect multiple includes              */
#define _SSWTS_AUTO_CONF_H


/*
 ***************************************************************************************************
 * Block for SSwtS
 ***************************************************************************************************
 */

#define SSWTS_BLK EEP_SSWTSDAT

/*
 ***************************************************************************************************
 * Enumerator list for Switch Id's
 ***************************************************************************************************
 */

/* MISRA RULE 32 VIOLATION:                                                                       */
/* It is necessary to initialise the enumerators in between due to design aspects                 */

typedef enum
{
    DUMMY_SID,      /* Dummy SID defined to remove compiler warning */
    SSWTS_DUMMY1_SID,  /* Software switch for Dummy1 */
    SSWTS_DUMMY2_SID,  /* Software switch for Dummy2 */
    

    SSWTS_NUM_ID_E

    
}SSwtS_Id_t;


/* _SSWTS_CONF_H                                                                                  */
#endif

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
 *     Public configuration header for structural component SSwtS
 *
 * \scope
 *********************************************************************
 */

#ifndef _LIBRARYABILITY_H
#ifndef _SSWTS_CONF_H                                 /* protect multiple includes              */
#define _SSWTS_CONF_H


/*
 ***************************************************************************************************
 * Users Configuration
 ***************************************************************************************************
 */

 /*************************************************************************************************/
 /* Define for dummy switch Id                                                                    */
 /* !! Do not change this value unless more than 255 switches are required !!                     */
 /*************************************************************************************************/


#define SSWTS_DUMMY_SID 0xFF


/**************************************************************************************************/
/* !!CAUTION!!: The variant data size indicates the size in bits of each variant                  */
/*              data in EEP block "Veh_Swt". A change of this value should be                     */
/*              followed by redefining of "Veh_Swt block in EEP                                   */
/* !! The value of SSWTS_VARDAT_SIZE can only be 1, 2, 4 or 8. Other values are not supported !! */
/**************************************************************************************************/


#define SSWTS_VARDAT_SIZE 4


/*
 ***************************************************************************************************
 * Configuration of Switch Id's
 ***************************************************************************************************
 */

typedef enum
{   /* if you are not sure what you are doing, only add lines at the end of this block, not in between */




    SSWTS_NUM_SID_E,    /*  <-- Add new switch Id's before this line                              */


}SSwtS_Id;



/* _SSWTS_CONF_H                                                                                  */
#endif

/* _LIBRARYABILITY_H                                                                              */
#endif

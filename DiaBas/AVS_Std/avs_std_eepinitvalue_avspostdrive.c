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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "avs_inf.h"

#if (EEP_POSTDRIVE_REQUIRED != FALSE)
#include "avs_priv.h"


/*
 **************************************************************************************************
 * Function Name        : Avs_EepInitValue_AvsPostDrive
 *
 * Function description : Initialisation funciton to initialise the EEP elements with the value
 *                      - from the initialisation calibration parameters for elements in the
 *                      - AVSPostDrive block in the EEP
 *
 * Input messages       : None
 *
 * Output messages      : None
 *
 * Return value         : Bool - False if Success
 *                      - True if Failed
 **************************************************************************************************
 */

bool Avs_EepInitValue_AvsPostDrive ( void )
{
    static Eep_AvsPostDrive_t EepCust_CopyBuffer_s;
    Avs_EepInfo_t eepstruct_s;
    Avs_EepInfo_t avspdeep_s = {EEP_AVSPOSTDRIVE};
    const void*  copy_from_p;
    void*  copy_to_p;
    void*  tempptr_pv;
    uint16 NumOfBytes_u16;
    uint8 data_au8[4];
    static uint8  order_st_u8  = 0;
    uint8  result_u8;
    AVS_Id_t  idx       = AVS_DEFAULT; /* Index of the Adjustment Value element. Starts with ONE as this the
                                first valid AVS element */
    bool  retVal;
    idx++;

    /* read whole Block from EEPROM to Buffer - Init was done just before function call */
    result_u8  = Eep_Read(EEP_AVSPOSTDRIVE, &EepCust_CopyBuffer_s, &order_st_u8);

    /* Check if read was successful and copy Callibrationdata to buffer */
    if ((EEP_READ_I_ACCEPTED == result_u8) && (EEP_ORDSTAT_I_SUCCEEDED == order_st_u8))
    {
        /* serch configuration structure for elements to copy from configuration */
        while ( idx < AVS_MAX_VAL )
        {
            /*Check if the element is of type AvsPostDrive */
            if ( Avs_IsPostdrive(idx) )
            {
                /* Check if the AVS element has an associated calibration parameter */
                if ( AVS_SUCCEEDED == Avs_GetCalInfo(idx, &data_au8[0]))
                {
                    /* Get the EEP information of the AVS element */
                    if (AVS_SUCCEEDED == Avs_GetEepInfo(idx,&eepstruct_s))
                    {
                        copy_from_p = &data_au8[0];
                        /* get destination pointer to EEP-element position in Buffer from
                         * configuration. Collect the address of AVSPostDrive structure in a
                         * void pointer first to avoid MISRA warning */
                        tempptr_pv = &EepCust_CopyBuffer_s;

                        copy_to_p = ((uint8*)(tempptr_pv)
                                + (eepstruct_s.xOfs_u16 - avspdeep_s.xOfs_u16));
                        /* get number of Bytes from configuration */
                        NumOfBytes_u16  = (uint16)  eepstruct_s.numBytes_u16;
                        /* Copy from Calibration data to EEPROM copy buffer */
                        /* The return value is not required */
                        (void) SrvB_MemCopy (copy_to_p, copy_from_p, (sint32) NumOfBytes_u16);
                    }
                }
            }
            /* Update the AVS element ID to point to the next element */
            idx++;
        }

        /* Customer Specific Implementation */
        AvsExtd_CusVar_EepInitValue_AvsPostDrive( &EepCust_CopyBuffer_s );

        /* write back the prepared buffer to EEPROM */
        result_u8  = Eep_Write(EEP_AVSPOSTDRIVE, &EepCust_CopyBuffer_s, &order_st_u8);
    }

    if ((EEP_WRITE_I_ACCEPTED == result_u8) && (EEP_ORDSTAT_I_SUCCEEDED == order_st_u8))
    {
        /* all Data was written successfully */
        retVal = FALSE;
    }
    else
    {
        /* Data was NOT written successfully - ERROR */
        retVal = TRUE;
    }

    return (retVal);
}
#endif

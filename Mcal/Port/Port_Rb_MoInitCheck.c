/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
/*!
 * \rba_comp Port
 *  @{
 */

#include "Port.h"
#include "Port_Prv.h"

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Port_Rb_MoInitCheck of PostBuild pointer
 *
 * \param[in] ConfigPtr    Pointer to a post build configuration structure
 *
 * \retval E_OK            Passed pointer is     equal to the active PostBuild pointer
 * \retval E_NOT_OK        Passed pointer is NOT equal to the active PostBuild pointer
 *
 * \rba_example
 * \code
 * #include "Dio.h"
 * void main(void)
 * {
 *       Port_Rb_MoInitCheck((const Dio_ConfigType*)&Port_PostBuildConfigName_Ex_4Cyl);
 * }
 * \endcode
 ***************************************************************************************************
 */

Std_ReturnType Port_Rb_MoInitCheck(const Port_ConfigType* xPbCfg_pcen)
{
    Std_ReturnType retval_uo;

    if(xPbCfg_pcen == NULL_PTR)
    {
        retval_uo = E_NOT_OK;
    }
    else if(    (Port_Prv_PbCfg_en          == *xPbCfg_pcen)                                   &&
                (Port_Prv_MaxPortPinId_uo   == Port_Prv_Pb_MaxPortPinId_acu16  [*xPbCfg_pcen]) &&
                (Port_Prv_PortPinCfg_pcpcu8 == Port_Prv_Pb_PortPinCfg_cpcpcpcu8[*xPbCfg_pcen]) &&
                (Port_Prv_RegInitCfg_pcst   == Port_Prv_Pb_RegInitCfg_cpcpcst  [*xPbCfg_pcen])
    )
    {
        retval_uo = E_OK;
    }
    else
    {
        retval_uo = E_NOT_OK;
    }

    return retval_uo;
}

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*! @} */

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
</RBHead>*/

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuAdc.h"
#include "Det.h"
#include "Mcu.h"
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION != 4u))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION != 0u))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//-------------------------------------------------------------------------------------------------------------------
// Constants
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUADC_START_SECTION_CONST_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

const rba_IoSigAdc_DeviceInterface_tst rba_IoMcuAdc_DeviceInterface_cst =
{
  &rba_IoMcuAdc_GetRatio,
  &rba_IoMcuAdc_GetRawRatio,
  &rba_IoMcuAdc_ForceLow,
  &rba_IoMcuAdc_Release,
#if (RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY == RBA_IOMCUADC_NEW)
  &rba_IoMcuAdc_StartConversion,
  &rba_IoMcuAdc_Reg2Ratio
#endif
};

#define  RBA_IOMCUADC_STOP_SECTION_CONST_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H


#define  RBA_IOMCUADC_START_SEC_DEFAULT_PBS_CLEARED_32
#include RBA_IOMCUADC_MEMMAP_H

const rba_IoMcuAdc_ConfigType* rba_IoMcuAdc_Prv_PbConfig_pcst;

#define  RBA_IOMCUADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include RBA_IOMCUADC_MEMMAP_H


//-------------------------------------------------------------------------------------------------------------------
// Code
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUADC_START_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H

/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */
void rba_IoMcuAdc_Init(const rba_IoMcuAdc_ConfigType* PbConfig_pcst)
{
  rba_IoMcuAdc_GroupType_tu8 GroupId;
  rba_IoMcuAdc_StatusType_ten GroupStatus_e;
  Std_ReturnType stReturn = E_OK;
  rba_IoMcuAdc_GroupType_tu8 GroupLoop_u8,TriggerLoop_u8;
  uint32 tiTimeout_u32;
  uint8 stsetupResultbuffer_u8 = 1u;
  uint8 stVal_u8;

#if ( RBA_IOMCUADC_CFG_DEV_ERROR_DETECT == STD_ON )
  if ( PbConfig_pcst == NULL_PTR )
  {
    // This IoMcuAdc implementation only supports post-build configuration
    (void) Det_ReportError(RBA_IOMCUADC_MODULE_ID, RBA_IOMCUADC_INSTANCE_ID, RBA_IOMCUADC_SERVICE_ID_INIT,
        RBA_IOMCUADC_E_PARAM_CONFIG);
    return;
  }
  if ( rba_IoMcuAdc_Prv_PbConfig_pcst != NULL_PTR )
  {
    // Pointer to selected post-build configuration data set already initialized -> illegal re-init
    (void) Det_ReportError(RBA_IOMCUADC_MODULE_ID, RBA_IOMCUADC_INSTANCE_ID, RBA_IOMCUADC_SERVICE_ID_INIT,
        RBA_IOMCUADC_E_SEQ_REINIT);
    return;
  }
#endif

  rba_IoMcuAdc_Prv_PbConfig_pcst = PbConfig_pcst;

  // Loop to initialize the result register address
  for ( GroupId = 0u; GroupId < rba_IoMcuAdc_Prv_PbConfig_pcst->totalno_groups_u8; GroupId++)
  {
    stReturn = rba_IoMcuAdc_SetupResultBuffer(GroupId, rba_IoMcuAdc_Prv_PbConfig_pcst->groupRamindex_u16[GroupId]);
#if ( RBA_IOMCUADC_CFG_DEV_ERROR_DETECT == STD_ON )
    if ( stReturn == E_NOT_OK )
    {
      // Development error if setup of RAM buffer doesn't happen
      (void) Det_ReportError(RBA_IOMCUADC_MODULE_ID, RBA_IOMCUADC_INSTANCE_ID, RBA_IOMCUADC_SERVICE_ID_INIT,
              RBA_IOMCUADC_E_NORESULTBUFFER);
      stsetupResultbuffer_u8 = 0u;
    }
#endif
    rba_IoMcuAdc_EnableGroupNotification(GroupId);
  }

  // Trigger the conversion of groups, if setting up of rambuffer happens successfully
  if ( stsetupResultbuffer_u8 == 1u )
  {
    for (TriggerLoop_u8=0u;TriggerLoop_u8<RBA_IOMCUADC_NUM_TRIGGER_TYPES;TriggerLoop_u8++)
    {
      const rba_IoMcuAdc_Trigger_tst* rba_IoMcuAdc_Trigg_acst =(
          (rba_IoMcuAdc_Prv_PbConfig_pcst->rba_IoMcu_trigger_ptst) + TriggerLoop_u8);

      // Prepare background conversion
      for (GroupLoop_u8 = 0u; GroupLoop_u8 < rba_IoMcuAdc_Trigg_acst->totalno_u8; GroupLoop_u8++)
      {
        if(rba_IoMcuAdc_Trigg_acst->groupTriggerType_en != Software)
        {
          GroupId = *((rba_IoMcuAdc_Trigg_acst->groupindex_u8 + GroupLoop_u8));
          tiTimeout_u32 = Mcu_Rb_GetSysTicks();
          do
          {
            GroupStatus_e = rba_IoMcuAdc_GetGroupStatus(GroupId);
            stVal_u8 = 0u;
            if (GroupStatus_e == rba_IoMcuAdc_stConversionIdle_e)
            {
              stVal_u8 = 1u;
              rba_IoMcuAdc_EnableHardwareTrigger(GroupId);
            }
          }
          while ((stVal_u8 == 0u) && ((Mcu_Rb_GetSysTicks() - tiTimeout_u32) < MCU_RB_US_TO_TICKS(2000u)));
        }
      }
    }
  }
}

/*!
 * \brief Checks the Initialisation Status this module.
 *
 * This function compares the postbuild pointer which has been set during init with the input pointer
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 *
 * \retval Std_ReturnType  E_OK     - If input pointer is identical to configured postbuild pointer
 *                         E_NOT_OK - In case the pointers are different or input pointer is set to NULL_PTR
 */
Std_ReturnType rba_IoMcuAdc_MoInitCheck(const rba_IoMcuAdc_ConfigType* PbConfig_pcst)
{
  return (Std_ReturnType)((PbConfig_pcst == rba_IoMcuAdc_Prv_PbConfig_pcst) ? E_OK : E_NOT_OK);
}

/*!
 * \brief
 *
 * Initializes ADC driver with the group specific result buffer start address where the conversion
 * results will be stored. The application has to ensure that the application buffer, where DataBufferPtr
 * points to, can hold all the conversion results of the specified group. The initialization with
 * Adc_SetupResultBuffer is required after reset, before a group conversion can be started.
 *
 * \param [in]  Group_u8      Numeric ID of an ADC channel group.
 * \param [in]  DataBufferPtr Pointer for reading the converted values of a channel group.
 *
 * \retval Std_ReturnType  E_OK     - result buffer pointer is initialized.
 *                         E_NOT_OK - result buffer pointer is not initialized.

 */
Std_ReturnType rba_IoMcuAdc_SetupResultBuffer(
        rba_IoMcuAdc_GroupType_tu8 Group_uo, rba_IoMcuAdc_ValueGroupType_tu16* DataBufferPtr)
{
  Std_ReturnType retVal_uo;
  retVal_uo = Adc_SetupResultBuffer(Group_uo, DataBufferPtr);
  return retVal_uo;
}

/*!
 * \brief
 *
 * Starts the conversion of all channels of the requested ADC Channel group.
 *
 * \param [in]  Group_u8      Numeric ID of an ADC channel group.
 */
void rba_IoMcuAdc_StartGroupConversion(rba_IoMcuAdc_GroupType_tu8 Group_uo)
{
  Adc_StartGroupConversion(Group_uo);
}

/*!
 * \brief
 *
 * Stops the conversion of the requested ADC Channel group.
 *
 * \param [in]  Group_u8      Numeric ID of an ADC channel group.
 */
void rba_IoMcuAdc_StopGroupConversion(rba_IoMcuAdc_GroupType_tu8 Group_uo)
{
  Adc_StopGroupConversion(Group_uo);
}

/*!
 * \brief
 *
 * Reads the group conversion result of the last completed conversion round of the requested group
 * and stores the channel values starting at the DataBufferPtr address. The group channel values
 * are stored in ascending channel number order.
 *
 * \param [in]  Group_u8       Numeric ID of an ADC channel group.
 * \param [in]  DataBufferPtr  Pointer for reading the converted values of a channel group.
 *
 * \retval Std_ReturnType  E_OK     - results are available and written to the data buffer
 *                         E_NOT_OK - no results are available or development error occurred
 */
Std_ReturnType rba_IoMcuAdc_ReadGroup(
        rba_IoMcuAdc_GroupType_tu8 Group_uo, rba_IoMcuAdc_ValueGroupType_tu16* DataBufferPtr)
{
  Std_ReturnType retVal_uo;
  retVal_uo = Adc_ReadGroup(Group_uo, DataBufferPtr);
  return retVal_uo;
}

/*!
 * \brief
 *
 * Enables the hardware trigger for the requested ADC Channel group.
 *
 * \param [in]  Group_u8     Numeric ID of an ADC channel group.
 */
void rba_IoMcuAdc_EnableHardwareTrigger(rba_IoMcuAdc_GroupType_tu8 Group_uo)
{
  Adc_EnableHardwareTrigger(Group_uo);
}

/*!
 * \brief
 *
 * Disables the hardware trigger for the requested ADC Channel group.
 *
 * \param [in]  Group_u8     Numeric ID of an ADC channel group.
 */
void rba_IoMcuAdc_DisableHardwareTrigger(rba_IoMcuAdc_GroupType_tu8 Group_uo)
{
  Adc_DisableHardwareTrigger(Group_uo);
}

/*!
 * \brief
 *
 * Enables the notification mechanism for the requested ADC Channel group.
 *
 * \param [in]  Group_u8     Numeric ID of an ADC channel group.
 */
void rba_IoMcuAdc_EnableGroupNotification(rba_IoMcuAdc_GroupType_tu8 Group_uo)
{
  Adc_EnableGroupNotification(Group_uo);
}

/*!
 * \brief
 *
 * Disables the notification mechanism for the requested ADC Channel group.
 *
 * \param [in]  Group_u8     Numeric ID of an ADC channel group.
 */
void rba_IoMcuAdc_DisableGroupNotification(rba_IoMcuAdc_GroupType_tu8 Group_uo)
{
  Adc_DisableGroupNotification(Group_uo);
}

/*!
 * \brief
 *
 * Returns the conversion status of the requested ADC Channel group.
 *
 * \param [in]  Group_u8                   Numeric ID of an ADC channel group.
 *
 * \retval rba_IoMcuAdc_StatusType_ten     The return value will represent whether the ADC Channel group is Idle or
 *                                         busy, whether the Conversion is completed or Stream Completed
 */
rba_IoMcuAdc_StatusType_ten rba_IoMcuAdc_GetGroupStatus(rba_IoMcuAdc_GroupType_tu8 Group_uo)
{
  rba_IoMcuAdc_StatusType_ten retVal_en;
  Adc_StatusType getStatus_en;
  getStatus_en = Adc_GetGroupStatus(Group_uo);

  switch (getStatus_en)
  {
      case ADC_BUSY:
          retVal_en = rba_IoMcuAdc_stConversionBusy_e;
          break;

      case ADC_COMPLETED:
          retVal_en = rba_IoMcuAdc_stConversionCompleted_e;
          break;

      case ADC_STREAM_COMPLETED:
          retVal_en = rba_IoMcuAdc_stConversionStreamCompleted_e;
          break;

      case ADC_IDLE:
      default:
          retVal_en = rba_IoMcuAdc_stConversionIdle_e;
          break;
  }
  return retVal_en;
}

/*!
 * \brief
 *
 * Returns the number of valid samples per channel, stored in the result buffer. Reads a pointer, pointing
 * to a position in the group result buffer. With the pointer position, the results of all group channels
 * of the last completed conversion round can be accessed.
 *
 * \param [in]  Group_u8                   Numeric ID of an ADC channel group.
 * \param [in]  PtrToSamplePtr             Pointer to result buffer pointer
 *
 * \retval rba_IoMcuAdc_StreamNumSample_tu8   Number of valid samples per channel.
 */
rba_IoMcuAdc_StreamNumSample_tu8 rba_IoMcuAdc_GetStreamLastPointer(
        rba_IoMcuAdc_GroupType_tu8 Group_uo, rba_IoMcuAdc_ValueGroupType_tu16** PtrToSamplePtr)
{
  rba_IoMcuAdc_StreamNumSample_tu8 retVal_u8 = 0u;
  retVal_u8 = Adc_GetStreamLastPointer(Group_uo, PtrToSamplePtr);
  return retVal_u8;
}

/*!
 * \brief :  Internal function
 * Returns the group id where the channel belongs
 *
 * \param [in] idSignal_u16              Numeric ID of an ADC channel.
 *
 * \retval rba_IoMcuAdc_GroupType_tu8    Numeric ID of an ADC channel group.
 */
rba_IoMcuAdc_GroupType_tu8 rba_IoMcuAdc_GetGroup(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  //"rba_IoMcuAdc_SigGrpDescs_acst" holding the address of array of descriptors of all signals
  const rba_IoMcuAdc_SigGrpConfig_tst* rba_IoMcuAdc_SigGrpDescs_acst = (
      rba_IoMcuAdc_Prv_PbConfig_pcst->rba_IoMcu_SigGrp_ptst);

  // Update the address index to appropriate signal in the dataset in rba_IoMcuAdc layer
  rba_IoMcuAdc_SigGrpDescs_acst = rba_IoMcuAdc_SigGrpDescs_acst + idSignal_u16;

  return (rba_IoMcuAdc_SigGrpDescs_acst->groupid);
}

/*Below listed functions are internal to rba_IoMcuAdc layer for realisation of Mx17 APIs using AUTOSAR MCAL ADC APIs*/

/*!
 * \brief MEDC17 legacy API to start the conversion of an analog input signal by software.
 *  This function starts the conversion of the analog input signal once selected by the xSignal
 *  argument.It performs this task by directing the call to Adc_StartGroupConversion(Group_uo).
 *
 *  \param   idSignal_u16     Signal Id of the input Signal.
 *  \return  Std_ReturnType   E_OK     - If the input Signal is having a Software Trigger type
 *                            E_NOT_OK - If the input Signal is not having Software Trigger type
 */
Std_ReturnType rba_IoMcuAdc_StartConversion(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  rba_IoMcuAdc_GroupType_tu8 Group_uo;
  Std_ReturnType retVal_uo = E_OK;

  //"rba_IoMcuAdc_SigGrpDescs_acst" holding the address of array of descriptors of all signals
  const rba_IoMcuAdc_SigGrpConfig_tst* rba_IoMcuAdc_SigGrpDescs_acst = (
      rba_IoMcuAdc_Prv_PbConfig_pcst->rba_IoMcu_SigGrp_ptst);

  // Update the address index to appropriate signal in the dataset in rba_IoMcuAdc layer
  rba_IoMcuAdc_SigGrpDescs_acst = rba_IoMcuAdc_SigGrpDescs_acst + idSignal_u16;

  if ((rba_IoMcuAdc_SigGrpDescs_acst->triggerType) == Software)
  {
    Group_uo = rba_IoMcuAdc_GetGroup(idSignal_u16);
    rba_IoMcuAdc_StartGroupConversion(Group_uo);
    retVal_uo = E_OK;
  }
  else
  {
#if ( RBA_IOMCUADC_CFG_DEV_ERROR_DETECT == STD_ON )
    (void) Det_ReportError(RBA_IOMCUADC_MODULE_ID, RBA_IOMCUADC_INSTANCE_ID, RBA_IOMCUADC_SERVICE_ID_STARTCONVERSION,
            RBA_IOMCUADC_E_NOTASOFTWARETRIGGER);
#endif
    retVal_uo = E_NOT_OK;
  }
  return retVal_uo;
}


/*!
 * \brief MEDC17 legacy API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the xSignal argument.
 *
 *  The functionality implemented by rba_IoMcuAdc_GetRatio() consists of the following parts:
 *
 *  - Routing: This maps a signal name (which usually describes the physical meaning of the
 *    respective analog signal) to a specific device/channel combination which defines where
 *    this signal is converted to its digital representation in the ECU hardware.
 *  - Ratiometric correction: This technique is used to gain maximum accuracy for signals that
 *    depend on a supply voltage different from the supply voltage used as the ADC reference.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 * \param [out] resVal_pu16  Normalized signal voltage, i.e. the ADC input voltage divided by
 *                           the corresponding ADC reference voltage.
 *
 * \retval Std_ReturnType  E_OK     - If the normalisation process is successful and the pointer
 *                                    is pointing to the resultant variable.
 *                         E_NOT_OK - Otherwise
 */
#if (RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY == RBA_IOMCUADC_OLD)
rba_IoMcuAdc_stSignal_tu16 rba_IoMcuAdc_GetRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  //"rba_IoMcuAdc_SigGrpDescs_acst" holding the address of array of descriptors of all signals
  const rba_IoMcuAdc_SigGrpConfig_tst* rba_IoMcuAdc_SigGrpDescs_acst = (
      rba_IoMcuAdc_Prv_PbConfig_pcst->rba_IoMcu_SigGrp_ptst);

  // Update the address index to appropriate signal in the dataset in rba_IoMcuAdc layer
  rba_IoMcuAdc_SigGrpDescs_acst = rba_IoMcuAdc_SigGrpDescs_acst + idSignal_u16;

  if((rba_IoMcuAdc_SigGrpDescs_acst->accessmode) == rba_IoMcuAdc_Directregister_mode)
  {
    // Direct Register Access  Mode - Return the value what is present in the internal Adc register (ICDR)
    return (rba_IoMcuAdc_stSignal_tu16)( ADC_RB_GET_RAW_VALUE((rba_IoMcuAdc_SigGrpDescs_acst->idSignal_ten)));
  }
  else
  {
    // Normal Access Mode - Return the value what is present in rba_IoMcuAdc RAM buffer
    return (rba_IoMcuAdc_stSignal_tu16)(*(rba_IoMcuAdc_SigGrpDescs_acst->signalrambuffer_pu16));
  }
}
#else
Std_ReturnType rba_IoMcuAdc_GetRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16, rba_IoMcuAdc_stSignal_ts16 *stRetVal_ps16)
{
  Std_ReturnType retVal_uo = E_OK;
  rba_IoMcuAdc_stSignal_tu32 uAdc_u32 = (rba_IoMcuAdc_stSignal_tu32)RBA_IOMCUADC_DEFAULT_VALUE;

  //"rba_IoMcuAdc_SigGrpDescs_acst" holding the address of array of descriptors of all signals
  const rba_IoMcuAdc_SigGrpConfig_tst* rba_IoMcuAdc_SigGrpDescs_acst = (
      rba_IoMcuAdc_Prv_PbConfig_pcst->rba_IoMcu_SigGrp_ptst);

  // Update the address index to appropriate signal in the dataset in rba_IoMcuAdc layer
  rba_IoMcuAdc_SigGrpDescs_acst = rba_IoMcuAdc_SigGrpDescs_acst + idSignal_u16;

  if((rba_IoMcuAdc_SigGrpDescs_acst->accessmode) == rba_IoMcuAdc_Directregister_mode)
  {
    // Direct Register Access  Mode - Return the value what is present in the internal Adc register (ICDR)
    uAdc_u32 = (rba_IoMcuAdc_stSignal_tu32)( ADC_RB_GET_RAW_VALUE((rba_IoMcuAdc_SigGrpDescs_acst->idSignal_ten)));
  }
  else
  {
    // Normal Access Mode - Return the value what is present in rba_IoMcuAdc RAM buffer
    uAdc_u32 = (rba_IoMcuAdc_stSignal_tu32)(*(rba_IoMcuAdc_SigGrpDescs_acst->signalrambuffer_pu16));
  }

  if (uAdc_u32 != (rba_IoMcuAdc_stSignal_tu32)RBA_IOMCUADC_DEFAULT_VALUE)
  {
    // Pack the result into a 16-bit value thereby making the conversion, independent of the resolution
    retVal_uo = rba_IoMcuAdc_Reg2Ratio(uAdc_u32, rba_IoMcuAdc_SigGrpDescs_acst->xResolution_u8, stRetVal_ps16);
  }
  else
  {
    // For DMA Access Mode, the corresponding rambuffer value will be set as 0xFFFF in rba_IoMcuAdc_PBcfg.c
    // The conversion results shall be read from DMA destination buffer and hence rba_IoMcuAdc_GetRatio returns E_NOT_OK
#if (RBA_IOMCUADC_CFG_DEV_ERROR_DETECT == STD_ON)
    (void) Det_ReportError(RBA_IOMCUADC_MODULE_ID, RBA_IOMCUADC_INSTANCE_ID, RBA_IOMCUADC_SERVICE_ID_GETRATIO,
            RBA_IOMCUADC_E_PARAM_CONFIG);
#endif
    retVal_uo = E_NOT_OK;
  }
  return retVal_uo;
}
#endif

/*!
 * \brief MEDC17 legacy API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the xSignal argument.
 *
 *  The functionality implemented by rba_IoMcuAdc_GetRawRatio() consists of the following parts:
 *
 *  The functionality implemented by rba_IoMcuAdc_GetRawRatio() consists of the routing only. This maps a
 *  signal name (which usually describes the physical meaning of the respective analog signal) to
 *  a specific device/channel combination which defines where this signal is converted to its
 *  digital representation in the ECU hardware. Different to rba_IoMcuAdc_GetRatio(), ratiometric
 *  correction is not performed here under all circumstances.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 * \param [out] resVal_pu16  Normalized signal voltage, i.e. the ADC input voltage divided by
 *                           the corresponding ADC reference voltage.
 *
 * \retval Std_ReturnType  E_OK     - If the normalisation process is successful and the pointer
 *                                    is pointing to the resultant variable.
 *                         E_NOT_OK - Otherwise
 */
#if (RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY == RBA_IOMCUADC_OLD)
rba_IoMcuAdc_stSignal_tu16 rba_IoMcuAdc_GetRawRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  // Currently Ratiometric support is not implemented. Hence the call is diverted to rba_IoMcuAdc_GetRatio().
  rba_IoMcuAdc_stSignal_tu16 resVal_u16;
  resVal_u16 = rba_IoMcuAdc_GetRatio(idSignal_u16);
  return resVal_u16;
}
#else
Std_ReturnType rba_IoMcuAdc_GetRawRatio(rba_IoMcuAdc_idSignal_tu16 idSignal_u16, rba_IoMcuAdc_stSignal_ts16 *stRetVal_ps16)
{
  // Currently Ratiometric support is not implemented. Hence the call is diverted to rba_IoMcuAdc_GetRatio().
  Std_ReturnType retVal_uo;
  retVal_uo = rba_IoMcuAdc_GetRatio(idSignal_u16, stRetVal_ps16);
  return retVal_uo;
}

#endif
/*!
 * \brief MEDC17 legacy API that forces an analog input line to low voltage.
 *  This function activates a test mode for the input signal selected by the xSignal argument.
 *  Whenever this test mode is active, the analog input line corresponding to the selected
 *  signal is pulled low and the actual signal input is temporarily disconnected. The test mode
 *  is usually available only for a small subset of analog input lines and is only used for
 *  ADC monitoring, not for regular ADC functionality.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 *
 * \retval Std_ReturnType  E_OK     - If the Signal is forced to low condition
 *                         E_NOT_OK - Signal is not having the required capability.
 */
#if (RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY == RBA_IOMCUADC_OLD)
void rba_IoMcuAdc_ForceLow(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  //"rba_IoMcuAdc_SigGrpDescs_acst" holding the address of array of descriptors of all signals
  const rba_IoMcuAdc_SigGrpConfig_tst* rba_IoMcuAdc_SigGrpDescs_acst = (
      rba_IoMcuAdc_Prv_PbConfig_pcst->rba_IoMcu_SigGrp_ptst);

  // Update the address index to appropriate signal in the dataset in rba_IoMcuAdc layer
  rba_IoMcuAdc_SigGrpDescs_acst = rba_IoMcuAdc_SigGrpDescs_acst + idSignal_u16;

  (void) Adc_Rb_StartForceLow(rba_IoMcuAdc_SigGrpDescs_acst->idSignal_ten);
}
#else
Std_ReturnType rba_IoMcuAdc_ForceLow(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  Std_ReturnType retVal_uo = E_OK;

  //"rba_IoMcuAdc_SigGrpDescs_acst" holding the address of array of descriptors of all signals
  const rba_IoMcuAdc_SigGrpConfig_tst* rba_IoMcuAdc_SigGrpDescs_acst = (
      rba_IoMcuAdc_Prv_PbConfig_pcst->rba_IoMcu_SigGrp_ptst);

  // Update the address index to appropriate signal in the dataset in rba_IoMcuAdc layer
  rba_IoMcuAdc_SigGrpDescs_acst = rba_IoMcuAdc_SigGrpDescs_acst + idSignal_u16;

  retVal_uo = Adc_Rb_StartForceLow(rba_IoMcuAdc_SigGrpDescs_acst->idSignal_ten);
  return retVal_uo;
}
#endif

/*!
 * \brief MEDC17 legacy API that releases an analog input line (counterpart to rba_IoMcuAdc_Release()).
 *  This function deactivates any test mode activated by a call to Adc_Rb_StopForceLow() for the input
 *  signal selected by the xSignal argument.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 *
 * \retval Std_ReturnType  E_OK     - If the Signal is released from Force Low condition
 *                         E_NOT_OK - Otherwise.
 */
#if (RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY == RBA_IOMCUADC_OLD)
void rba_IoMcuAdc_Release(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  // Unused Parameter - rba_IoMcuAdc_Release is a normal/common operation for all analog inputs
  (void) idSignal_u16;

  // Call the driver function - Pull-down resistors will be disabled at the end of the function call
  Adc_Rb_StopForceLow();
}
#else
Std_ReturnType rba_IoMcuAdc_Release(rba_IoMcuAdc_idSignal_tu16 idSignal_u16)
{
  Std_ReturnType retVal_uo = E_OK;

  // Unused Parameter - rba_IoMcuAdc_Release is a normal/common operation for all analog inputs
  (void) idSignal_u16;

  // Call the driver function - Pull-down resistors will be disabled at the end of the function call
  Adc_Rb_StopForceLow();

  // There is no call of DET in the driver. Hence return E_OK always
  return retVal_uo;
}
#endif

#define  RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

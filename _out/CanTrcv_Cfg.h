/*<BASDKey>
 **********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2015 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanTrcv$
* $Class_____:XPT$
* $Name______:cantrcv_copyright$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
 
/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: B_BSW_AR40.18.0.3                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.3.0.4                 ECU Parameter Definition Version
 *

 </VersionHead>*/


/**
 ***************************************************************************************************
 * \moduledescription
 *                      CanTrcv Auto generated configuration header file
 *
 * \scope               CONF
 ***************************************************************************************************
 */

#ifndef CANTRCV_CFG_H_
#define CANTRCV_CFG_H_


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define CANTRCV_PRV_GEN_MAJOR_VERSION    18
#define CANTRCV_PRV_GEN_MINOR_VERSION    0
#define CANTRCV_PRV_GEN_PATCH_VERSION    3

#define CANTRCV_CFG_CONFIGURED

#define CANTRCV_VARIANT                CANTRCV_VARIANT_PRECOMPILE    // Tool does not support Postbuild

#define CANTRCV_CFG_NUMBER_OF_CANTRCV  2u


#define CANTRCV_CANTRCV_CY327    0      /*  Index for CanTrcv_CY327 CY327 */
#define CANTRCV_CANTRCV_TJA1042    1      /*  Index for CanTrcv_TJA1042 TJA1042 */
#define CANTRCV_IDX_LIST  CANTRCV_CANTRCV_CY327,  CANTRCV_CANTRCV_TJA1042

#define CANTRCV_INDEX_OFFSET  0

/* Symbolic Names for CanTrcvChannelId */
#define  CanTrcvConf_CanTrcvChannel_CanTrcvChannel_CY327   0  // CanTrcv : CanTrcv_CY327
#define  CanTrcvConf_CanTrcvChannel_CanTrcvChannel_TJA1042   1  // CanTrcv : CanTrcv_TJA1042

/* Wakeup Enabled if one CanTrcv is configured with CANTRCV_WAKEUP_BY_POLLING = ON */
#define CANTRCV_CFG_WAKEUP_BY_NODE_USED STD_OFF

#ifndef CANTRCV_ECUM_USED   // Value could be overwritten in integrator code
# define CANTRCV_ECUM_USED   STD_ON
#endif
/* Wakeup Reason functionality in SetWakeupMode */
#define CANTRCV_CFG_CLEAR_WUPREASON_IN_SETWAKEUPMODE STD_OFF

/* Enables partial network API */
#define CANTRCV_HW_PN_SUPPORT STD_OFF

/* As defined in AR SWS parameter configures the availability of CanTrcv_GetVersionInfo */
#define CANTRCV_GET_VERSION_INFO STD_OFF

/* enables/disables DET (at least for one trcv)*/
#define CANTRCV_CFG_DET_ENABLE   STD_ON

/* enables/disables DEM (at least for one trcv)*/
#define CANTRCV_CFG_DEM_ENABLE   STD_ON

#define CANTRCV_CFG_CY327_USED              STD_ON
#define CANTRCV_CFG_CY327_WAKEPIN_USED      STD_ON
#define CANTRCV_CFG_DIO_DEFAULT             STD_ON
#define CANTRCV_CFG_SPI_USED                STD_OFF
#define CANTRCV_CFG_SPI_SEQ_MAX             0
#define CANTRCV_CFG_SPI_DATA_MAX            0
#define CANTRCV_INDICATION_ASYNC            0
#define CANTRCV_INDICATION_IMMEDIATELY      1
#define CANTRCV_CFG_RB_INDICATION_BEHAVIOUR CANTRCV_INDICATION_ASYNC

/* SPI: STD_ON: external buffers are used; STD_OFF: internal buffers are used */
/* value is set according SPI_CHANNEL_BUFFERS_ALLOWED */
#define CANTRCV_SPI_EXTERNBUFFER            STD_ON
#define CANTRCV_CFG_SPI_TJA1145_USED        STD_OFF
#define CANTRCV_CFG_CS9XX_USED              STD_OFF
#define CANTRCV_CFG_BUS_ERR_FLAG_GENERAL    STD_OFF



/* enables/disables ASR3 Api(for all trcv)*/
#define CANTRCV_CFG_USE_ASR31_API   STD_OFF

#endif


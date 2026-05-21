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
* $Namespace_:\Comp\Xcp$
* $Class_____:C$
* $Name______:Xcp_ReceiveCommand$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"
#include "Xcp_Priv.h"


/***************************************************************************************************
* Variables
***************************************************************************************************/

/************************** START CONST UNSPECIFIED ***********************************/
/* MAP CONST UNSPECIFIED VAR  */
#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"

static const Xcp_CmdTable_t  Xcp_CmdActiveTable_as[] =
{
  /* FF */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdConnect)           ,XCP_RESOURCE_NONE,   XCP_CMD_CONNECT_LENGTH                 },
  /* FE */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdDisconnect)        ,XCP_RESOURCE_NONE,   XCP_CMD_DISCONNECT_LENGTH              },
  /* FD */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetStatus)         ,XCP_RESOURCE_NONE,   XCP_CMD_GET_STATUS_LENGTH              },
  /* FC */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdSynch)             ,XCP_RESOURCE_NONE,   XCP_CMD_SYNCH_LENGTH                   },
  /* FB */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetCommModeInfo)   ,XCP_RESOURCE_NONE,   XCP_CMD_GET_COMM_MODE_INFO_LENGTH      },
  /* FA */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetId)             ,XCP_RESOURCE_NONE,   XCP_CMD_GET_ID_LENGTH                  },
  /* F9 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   XCP_CMD_SET_REQUEST_LENGTH             },
  /* F8 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetSeed)           ,XCP_RESOURCE_NONE,   XCP_CMD_GET_SEED_LENGTH                },
  /* F7 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdUnlock)            ,XCP_RESOURCE_NONE,   XCP_CMD_UNLOCK_LENGTH_MIN              },
  /* F6 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdSetMta)            ,XCP_RESOURCE_NONE,   XCP_CMD_SET_MTA_LENGTH                 },
  /* F5 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdUpload)            ,XCP_RESOURCE_NONE,   XCP_CMD_UPLOAD_LENGTH                  },
  /* F4 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdShortUpload)       ,XCP_RESOURCE_NONE,   XCP_CMD_SHORT_UPLOAD_LENGTH            },
  /* F3 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdBuildChecksum)     ,XCP_RESOURCE_NONE,   XCP_CMD_BUILD_CHECKSUM_LENGTH          },
  /* F2 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdTransportLayerCmd) ,XCP_RESOURCE_NONE,   XCP_CMD_TRANSPORT_LAYER_CMD_LENGTH_MIN },
  /* F1 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdUserCmd)           ,XCP_RESOURCE_NONE,   XCP_CMD_USER_CMD_LENGTH_MIN            },
#if(XCP_CALIBRATION_CAL == STD_ON)
  /* F0 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdDownload)          ,XCP_RESOURCE_CALPAG, XCP_CMD_DOWNLOAD_LENGTH_MIN            },
  /* EF */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdDownloadNext)      ,XCP_RESOURCE_CALPAG, XCP_CMD_DOWNLOAD_NEXT_LENGTH_MIN       },
  /* EE */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdDownloadMax)       ,XCP_RESOURCE_CALPAG, XCP_CMD_DOWNLOAD_MAX_LENGTH_MIN        },
  /* ED */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdShortDownload)     ,XCP_RESOURCE_CALPAG, XCP_CMD_SHORT_DOWNLOAD_LENGTH_MIN      },
  /* EC */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdModifyBits)        ,XCP_RESOURCE_CALPAG, XCP_CMD_MODIFY_BITS_LENGTH             },
#else
  /* F0 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_DOWNLOAD_LENGTH_MIN            },
  /* EF */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_DOWNLOAD_NEXT_LENGTH_MIN       },
  /* EE */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_DOWNLOAD_MAX_LENGTH_MIN        },
  /* ED */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_SHORT_DOWNLOAD_LENGTH_MIN      },
  /* EC */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_MODIFY_BITS_LENGTH             },
#endif
#if((XCP_CALIBRATION_CAL == STD_ON) && (XCP_PAGE_SWITCHING_PAG == STD_ON))
  /* EB */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdSetCalPage)        ,XCP_RESOURCE_CALPAG, XCP_CMD_SET_CAL_PAGE_LENGTH            },
  /* EA */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetCalPage)        ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_CAL_PAGE_LENGTH            },
  /* E9 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetPagProcessorInfo),XCP_RESOURCE_CALPAG, XCP_CMD_GET_PAG_PROCESSOR_INFO_LENGTH  },
  /* E8 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetSegmentInfo)    ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_SEGMENT_INFO_LENGTH        },
  /* E7 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetPageInfo)       ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_PAGE_INFO_LENGTH           },
  /* E6 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_SET_SEGMENT_MODE_LENGTH        },
  /* E5 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_SEGMENT_MODE_LENGTH        },
  /* E4 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdCopyCalPage)       ,XCP_RESOURCE_CALPAG, XCP_CMD_COPY_CAL_PAGE_LENGTH           },
#else
  /* EB */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_SET_CAL_PAGE_LENGTH            },
  /* EA */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_CAL_PAGE_LENGTH            },
  /* E9 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_PAG_PROCESSOR_INFO_LENGTH  },
  /* E8 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_SEGMENT_INFO_LENGTH        },
  /* E7 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_PAGE_INFO_LENGTH           },
  /* E6 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_SET_SEGMENT_MODE_LENGTH        },
  /* E5 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_GET_SEGMENT_MODE_LENGTH        },
  /* E4 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_CALPAG, XCP_CMD_COPY_CAL_PAGE_LENGTH           },
#endif
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  /* E3 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdClearDaqList)      ,XCP_RESOURCE_DAQ,    XCP_CMD_CLEAR_DAQ_LIST_LENGTH          },
  /* E2 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdSetDaqPtr)         ,XCP_RESOURCE_DAQ,    XCP_CMD_SET_DAQ_PTR_LENGTH             },
  /* E1 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdWriteDaq)          ,XCP_RESOURCE_DAQ,    XCP_CMD_WRITE_DAQ_LENGTH               },
  /* E0 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdSetDaqListMode)    ,XCP_RESOURCE_DAQ,    XCP_CMD_SET_DAQ_LIST_MODE_LENGTH       },
  /* DF */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetDaqListMode)    ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_LIST_MODE_LENGTH       },
  /* DE */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdStartStopDaqList)  ,XCP_RESOURCE_DAQ,    XCP_CMD_START_STOP_DAQ_LIST_LENGTH     },
  /* DD */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdStartStopSynch)    ,XCP_RESOURCE_DAQ,    XCP_CMD_START_STOP_SYNCH_LENGTH        },
  /* DC */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdGetDaqClock)       ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_CLOCK_LENGTH           },
  /* DB */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_READ_DAQ_LENGTH                },
  /* DA */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_PROCESSOR_INFO_LENGTH  },
  /* D9 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_RESOLUTION_INFO_LENGTH },
  /* D8 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_LIST_INFO_LENGTH       },
  /* D7 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_EVENT_INFO_LENGTH      },
  /* D6 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdFreeDaq)           ,XCP_RESOURCE_DAQ,    XCP_CMD_FREE_DAQ_LENGTH                },
  /* D5 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdAllocDaq)          ,XCP_RESOURCE_DAQ,    XCP_CMD_ALLOC_DAQ_LENGTH               },
  /* D4 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdAllocOdt)          ,XCP_RESOURCE_DAQ,    XCP_CMD_ALLOC_ODT_LENGTH               },
  /* D3 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdAllocOdtEntry)     ,XCP_RESOURCE_DAQ,    XCP_CMD_ALLOC_ODT_ENTRY_LENGTH         },
#else
  /* E3 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_CLEAR_DAQ_LIST_LENGTH          },
  /* E2 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_SET_DAQ_PTR_LENGTH             },
  /* E1 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_WRITE_DAQ_LENGTH               },
  /* E0 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_SET_DAQ_LIST_MODE_LENGTH       },
  /* DF */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_LIST_MODE_LENGTH       },
  /* DE */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_START_STOP_DAQ_LIST_LENGTH     },
  /* DD */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_START_STOP_SYNCH_LENGTH        },
  /* DC */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_CLOCK_LENGTH           },
  /* DB */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_READ_DAQ_LENGTH                },
  /* DA */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_PROCESSOR_INFO_LENGTH  },
  /* D9 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_RESOLUTION_INFO_LENGTH },
  /* D8 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_LIST_INFO_LENGTH       },
  /* D7 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_GET_DAQ_EVENT_INFO_LENGTH      },
  /* D6 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_FREE_DAQ_LENGTH                },
  /* D5 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_ALLOC_DAQ_LENGTH               },
  /* D4 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_ALLOC_ODT_LENGTH               },
  /* D3 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_ALLOC_ODT_ENTRY_LENGTH         },
#endif
/* Programming commands */
  /* D2 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_START_LENGTH           },
  /* D1 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_CLEAR_LENGTH           },
  /* D0 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_LENGTH_MIN             },
  /* CF */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_RESET_LENGTH           },
  /* CE */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PGM_PROCESSOR_INFO_LENGTH      },
  /* CD */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_GET_SECTOR_INFO_LENGTH         },
  /* CC */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_PREPARE_LENGTH         },
  /* CB */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_FORMAT_LENGTH          },
  /* CA */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_NEXT_LENGTH_MIN        },
  /* C9 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_MAX_LENGTH_MIN         },
  /* C8 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_PGM,    XCP_CMD_PROGRAM_VERIFY_LENGTH          },
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  /* C7 */  {(Xcp_CmdFunctionPtr)(&Xcp_CmdWriteDaqMultiple)  ,XCP_RESOURCE_DAQ,    XCP_CMD_WRITE_DAQ_MULTIPLE_LENGTH_MIN  },  /* Because of this PGM commands have to be in the table */
#else
  /* C7 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_DAQ,    XCP_CMD_WRITE_DAQ_MULTIPLE_LENGTH_MIN  },  /* Because of this PGM commands have to be in the table */
#endif
/* Empty commands */
  /* C6 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   0                                      },
  /* C5 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   0                                      },
  /* C4 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   0                                      },
  /* C3 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   0                                      },
  /* C2 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   0                                      },
  /* C1 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   0                                      },
  /* C0 */  {(Xcp_CmdFunctionPtr)(NULL_PTR)                  ,XCP_RESOURCE_NONE,   0                                      },
};

#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
/************************** END CONST UNSPECIFIED ***********************************/


/***************************************************************************************************
* Functions
***************************************************************************************************/
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This service handles the several command requests
\param in     : XcpPacket    - pointer to the received XcpPacket
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_ReceiveCommand(const PduInfoType* XcpPacketPtr, uint8 protLayerId)
{
  /* Local variables */
  uint8 commandIndex_u8;

  commandIndex_u8 = (uint8) (0xFFu - XcpPacketPtr->SduDataPtr[0]); /* PID was checked to be >= 0xC0 in the function calling this function */

  /* Connected state is ensured in Xcp_Receive */
  /* Check if function pointer is set and required resource is enabled */
  if (  ( Xcp_CmdActiveTable_as[commandIndex_u8].Command_pfct == NULL_PTR )
     || ((Xcp_CmdActiveTable_as[commandIndex_u8].ResourceMask_u8 & (uint8) (~Xcp_GlobalNoInit.EnabledResources_u8)) != 0)
     )
  {
    /* Error packet code: 0x20 */
    Xcp_SendErrRes(XCP_ERR_CMD_UNKNOWN, protLayerId);
  }
#if(XCP_SEED_AND_KEY == STD_ON)
  else if ((Xcp_CmdActiveTable_as[commandIndex_u8].ResourceMask_u8 & Xcp_NoInit[protLayerId].Session.ResourceProtStatus_u8) != 0)
  {
    /* Command is locked */
    /* Send Error packet code 0x25 */
    Xcp_SendErrRes(XCP_ERR_ACCESS_LOCKED, protLayerId);
  }
#endif
  else if (XcpPacketPtr->SduLength < Xcp_CmdActiveTable_as[commandIndex_u8].CmdMinLength_u8)     /* Check packet length */
  {
    /* Send Command Syntax error */
    Xcp_SendErrRes(XCP_ERR_CMD_SYNTAX, protLayerId);
  }
  else /* all checks have been passed */
  {
    /* Call the command */
    Xcp_CmdActiveTable_as[commandIndex_u8].Command_pfct(XcpPacketPtr, protLayerId);
  }

#if (XCP_CMD_RECEIVED_NOTIFICATION == STD_ON)
  /* Notification for every received command */
  XcpAppl_CmdReceived(XcpPacketPtr->SduDataPtr, (uint8)XCP_MIN(XcpPacketPtr->SduLength,255u), protLayerId);
#endif
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
* 
* AR40.17.2.0; 0     12.06.2015 BSH4KOR
*   CSCRM00868961;CSCRM00868964;CSCRM00877970;CSCRM00813985;CSCRM00880810;CSCRM0
*   0813998;CSCRM00877803;CSCRM00877437;CSCRM00877155
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874878;CSCRM00847320;CSCRM00798071;CSCRM00845865;CSCRM00792375;CSCRM0
*   0868191;CSCRM00836960;CSCRM00847319
* 
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00795427	[XCP] Re-checkin of Xcp_BswDoc.arxml without history
*   CSCRM00789004	[ComStd][Xcp] Porting of all the changes from AR40.16.0.1 to 
*   AR40.16.2.0
*   CSCRM00784171	[XCP] XCP 1.3 preparation
*   CSCRM00786167	[ComPtc-Xcp][DGS][XCP1.3] BUILD_CHECKSUM
*   CSCRM00785141	[XCP] Non functional changes to fulfill HIS metrics
*   CSCRM00782769	[XCP] New API Xcp_GetConnectedTransportLayerId()
*   CSCRM00781565	[XCP] Offset based DAQ configuration
*   CSCRM00785142	[XCP] Non functional changes to fulfill HIS metrics - review +
*    test
*   CSCRM00775078	[XCP] Xcp shall validate and generate with empty XcpA2LFile 
*   configuration
* 
* AR40.16.1.0; 0     30.01.2015 BSH4KOR
*   CSCRM00666518	[XCP] Review findings shall be fixed
*   CSCRM00771787	[XCP] Change global variable suffixes
*   CSCRM00776838	[XCP] Change global variable suffixes - Testing
*   CSCRM00778319	[XCP][DGS] DAQ config change from pointer based to offset 
*   based
* 
* AR40.16.0.0; 1     23.01.2015 BSH4KOR
*   CSCRM00756497	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx - review 
*   and test task
*   CSCRM00760035	[XCP] Rework DAQ Commands review and test task
*   CSCRM00758175	[XCP] Length check before use of Xcp_MemCopy - review and test
*   CSCRM00763297	[XCP] Command: GET_DAQ_LIST_MODE review and test task
*   CSCRM00710151	[ComPtc-Xcp][DGS]Review: Use of "Complex Driver" for 
*   Can-Transmit used in XCP
*   CSCRM00730655	[XCP] review, test, testplan - Rework aspect files for CAN and
*    SoAd
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765020	[XCP] Change Ethernet Transmit approach like in FlexRay - 
*   review and test task
*   CSCRM00754088	[XCP] AEEE support for XcpTimestampUnit and 
*   Xcp_Cfg_Bswmd.arxml
*   CSCRM00758483	[XCP] XCPonCAN: TxPdu shall support RES_ERR_EV_SERV_DAQ
*   CSCRM00754086	[ComPtc-Xcp][DGS] XCP WriteProtection setting validation in 
*   BCT run
*   CSCRM00765489	[XCP] test and review: Check SetMTA is sent before MTA is used
*   CSCRM00691169	[XCP] Activation of INPUT_VALIDATION1 in the AR4.0 COMP 
*   specific BAMF
*   CSCRM00756496	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx
*   CSCRM00754497	[XCP] Length check before use of Xcp_MemCopy
*   CSCRM00757284	[XCP] Rework aspect file SoAd_Xcp_Aspects.ext
*   CSCRM00760033	[XCP] Rework DAQ Commands task
*   CSCRM00765019	[XCP] Change Ethernet Transmit approach like in FlexRay
*   CSCRM00762644	[ComPtc-Xcp][DGS] Disable STIM and CAL
*   CSCRM00709751	[ComPtc-Xcp][DGS] Use of "Complex Driver" for Can-Transmit 
*   used in XCP
*   CSCRM00736157	[ComPtc-Xcp][DGS] Dynamical Memory Management ED/PD
*   CSCRM00765488	[XCP] Check SetMTA is sent before MTA is used
*   CSCRM00739188	[XCP] A2L file support for extended CAN-ID
*   CSCRM00723536	[ComPtc-Xcp][DGS] Master-Slave for XCP1.2
* 
* AR40.16.0.0; 0     08.01.2015 KHS4KOR
*   CSCRM00756497	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx - review 
*   and test task
*   CSCRM00760035	[XCP] Rework DAQ Commands review and test task
*   CSCRM00758175	[XCP] Length check before use of Xcp_MemCopy - review and test
*   CSCRM00763297	[XCP] Command: GET_DAQ_LIST_MODE review and test task
*   CSCRM00710151	[ComPtc-Xcp][DGS]Review: Use of "Complex Driver" for 
*   Can-Transmit used in XCP
*   CSCRM00730655	[XCP] review, test, testplan - Rework aspect files for CAN and
*    SoAd
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765020	[XCP] Change Ethernet Transmit approach like in FlexRay - 
*   review and test task
*   CSCRM00754088	[XCP] AEEE support for XcpTimestampUnit and 
*   Xcp_Cfg_Bswmd.arxml
*   CSCRM00758483	[XCP] XCPonCAN: TxPdu shall support RES_ERR_EV_SERV_DAQ
*   CSCRM00754086	[ComPtc-Xcp][DGS] XCP WriteProtection setting validation in 
*   BCT run
*   CSCRM00765489	[XCP] test and review: Check SetMTA is sent before MTA is used
*   CSCRM00691169	[XCP] Activation of INPUT_VALIDATION1 in the AR4.0 COMP 
*   specific BAMF
*   CSCRM00756496	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx
*   CSCRM00754497	[XCP] Length check before use of Xcp_MemCopy
*   CSCRM00757284	[XCP] Rework aspect file SoAd_Xcp_Aspects.ext
*   CSCRM00760033	[XCP] Rework DAQ Commands task
*   CSCRM00765019	[XCP] Change Ethernet Transmit approach like in FlexRay
*   CSCRM00762644	[ComPtc-Xcp][DGS] Disable STIM and CAL
*   CSCRM00709751	[ComPtc-Xcp][DGS] Use of "Complex Driver" for Can-Transmit 
*   used in XCP
*   CSCRM00736157	[ComPtc-Xcp][DGS] Dynamical Memory Management ED/PD
*   CSCRM00765488	[XCP] Check SetMTA is sent before MTA is used
*   CSCRM00739188	[XCP] A2L file support for extended CAN-ID
*   CSCRM00723536	[ComPtc-Xcp][DGS] Master-Slave for XCP1.2
* 
* AR40.15.2.0; 0     01.12.2014 BSH4KOR
*   CSCRM00660595	[XCP] Command: WRITE_DAQ and WRITE_DAQ_MULTIPLE
*   CSCRM00741591	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
*    - test task
*   CSCRM00719480	[XCP] test, testplan, review Command: WRITE_DAQ and 
*   WRITE_DAQ_MULTIPLE
*   CSCRM00739650	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands
*   CSCRM00748177	[XCP] Doxygen shall be done for Xcp
*   CSCRM00747404	[XCP] XCPonFlexRay: necessary bugfixes
*   CSCRM00742177	[XCP] Bugfix Bits in Connect Command
*   CSCRM00751990	[XCP] test & review APIs Xcp_Sendxxx shall be called with 
*   pointer to global variable
*   CSCRM00737687	[XCP] XCPonFlexRay: Add validation checks
*   CSCRM00742178	[XCP] review and test: Bugfix Bits in Connect Command
*   CSCRM00740432	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP
*   CSCRM00745959	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP - Review, 
*   Test
*   CSCRM00751968	[XCP] APIs Xcp_Sendxxx shall be called with pointer to global 
*   variable
*   CSCRM00739653	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands - test
*    task
*   CSCRM00743983	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h
*   CSCRM00743871	[XCP] DAQ commands: commands sequence updated
*   CSCRM00745558	[XCP] Command types shall not use enum
*   CSCRM00740304	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*    - test  task
*   CSCRM00743872	[XCP] DAQ commands: commands sequence updated - test task
*   CSCRM00740302	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*   CSCRM00743986	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h - Review 
*   + Test
*   CSCRM00741587	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
* 
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00729716	[XCP] XCPonFlexRay - Frame concatenation
*   CSCRM00732881	[XCP] XCPonFlexRay - Basic Hardware Testing for updated code
*   CSCRM00737294	XCPonFlexRay - TL commands
*   CSCRM00733591	[XCP] Commands ALLOC_ODT and ALLOC_ODT_ENTRY reworked
*   CSCRM00733593	[XCP] Commands: ALLOC_ODT and ALLOC_ODT_ENTRY rework - review 
*   and test task
*   CSCRM00730030	[ComPtc-Xcp][DGS] ReadProtection in BuildChecksum command
*   CSCRM00718388	[XCP] testplan, test and review: DET check for else paths
*   CSCRM00718387	[XCP] DET check for else paths
*   CSCRM00729564	[XCP]test, review: stim shall store data, if daq is not 
*   running
*   CSCRM00729563	[XCP] stim shall store data, if daq is not running
*   CSCRM00729672	[XCP] Rework FREE_DAQ and ALLOC_DAQ commands
*   CSCRM00729674	[XCP] Rework FREE_DAQ and ALLOC_DAQ commands - review and test
*    task
*   CSCRM00735050	[XCP] Bugfix Alignment of DAQ Buffers
*   CSCRM00735051	[XCP] Review Bugfix Alignment of DAQ Buffers
* 
* AR40.15.0.0; 0     16.10.2014 BSH4KOR
*   CSCRM00713318	[XCP] [DGS] Change used MemMap sections
*   CSCRM00715507	[XCP] Add check for PduLength >= 1 in Xcp_CanIfRxIndication
*   CSCRM00719478	[XCP] test, review, testplan Add check for PduLength >= 1 in 
*   Xcp_CanIfRxIndication
*   CSCRM00712309	[XCP] Command: CONNECT: Change error response of unsupported 
*   modes
*   CSCRM00711959	[XCP] Provide MemMap section for XcpAppl_ functions
*   CSCRM00729524	[XCP] Release notes must contain visible changes for 
*   integrator
*   CSCRM00716844	[XCP] Rework BAMF file
*   CSCRM00715081	[XCP] Split XcpTransportLayerType - review, testplan, test
*   CSCRM00714549	[XCP] Split XcpTransportLayerType from ETHERNET to 
*   ETHERNET_TCP and ETHERNET_UDP
*   CSCRM00721313	[XCP] test and review: Stim shall work with timestamp
*   CSCRM00721305	[XCP] Stim shall work with timestamp
*   CSCRM00719685	[XCP] Testplans and tests for August and July 2014 baselines
*   CSCRM00713740	[XCP] XCPonEth - Remove XcpOnEthernet_Cbk.h file after 
*   SoAd_PBcfg_c.xpt update
*   CSCRM00717248	[XCP] XCPonEth - Review task for remove of XcpOnEthernet_Cbk.h
*    file
*   CSCRM00699191	[XCP] XCPonFlexRay - First test on hardware
*   CSCRM00656398	[XCP] XCPonFlexRay - Basic Feature for BMW 35up project.
*   CSCRM00679846	[XCP] XcpOnFlexRay - configuration generation
*   CSCRM00717107	[XCP] XCPonFlexRay - Test XcpOnFr for DAQ
*   CSCRM00717111	[XCP] XCPonFlexRay - SIM environment shall support 
*   XcpOnFlexRay
*   CSCRM00682163	[XCP] XCPonFlexRay - A2L file generation
*   CSCRM00723045	[XCP][DGS] Timestamp shall be fixed
*   CSCRM00708673	[CUBAS] XCP:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
*   CSCRM00708667	[ComStd] XCP: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*********************************************************************************************
 *   This is an automatically generated file! D o  n o t   e d i t ! 
 *   
 *   The file is created by the DSM scripts based on the information given by the
 *   MSR modul definition files.
 *  
 *********************************************************************************************/
/* definition of status array and help variables */
#include "common.h"
#include "dsq_inf.h"

__PRAGMA_USE__dsm__1_5ms__constant__x16__START
const uint16 DSM_ctCfgDSQMax = DSQ_NUM_MAX ;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

/* One constant definition per DSQ Element */
__PRAGMA_USE__dsm__1_5ms__constant__s16__START
const DSM_DSQType DSQ_ACCIntv = { 635 }; 
const DSM_DSQType DSQ_ACCSt = { 636 }; 
const DSM_DSQType DSQ_ACClntP = { 637 }; 
const DSM_DSQType DSQ_AMTR = { 638 }; 
const DSM_DSQType DSQ_APPDiaDrft = { 639 }; 
const DSM_DSQType DSQ_APPHiImpdSig1DefDet = { 640 }; 
const DSM_DSQType DSQ_APPHiImpdSig2DefDet = { 641 }; 
const DSM_DSQType DSQ_APPKdLrnActv = { 642 }; 
const DSM_DSQType DSQ_APPPrefilg = { 643 }; 
const DSM_DSQType DSQ_AirCClgDem = { 644 }; 
const DSM_DSQType DSQ_AirCCmprActr = { 645 }; 
const DSM_DSQType DSQ_AirCCmprRedTrq = { 646 }; 
const DSM_DSQType DSQ_AirCHtg = { 647 }; 
const DSM_DSQType DSQ_AirCNIdlDem = { 648 }; 
const DSM_DSQType DSQ_AirCNoHtgPwrDem = { 649 }; 
const DSM_DSQType DSQ_AirCShOffVlvDiag = { 650 }; 
const DSM_DSQType DSQ_AirCStrtStop = { 651 }; 
const DSM_DSQType DSQ_AirCThmMng = { 652 }; 
const DSM_DSQType DSQ_AirCVentLd = { 653 }; 
const DSM_DSQType DSQ_AirCWtPmpReq = { 654 }; 
const DSM_DSQType DSQ_AirbgSeatBeltLckDrv = { 655 }; 
const DSM_DSQType DSQ_AltIOActr = { 656 }; 
const DSM_DSQType DSQ_AltIOLoad = { 657 }; 
const DSM_DSQType DSQ_AuxHtgFlPmpReq = { 658 }; 
const DSM_DSQType DSQ_AuxHtgSt = { 659 }; 
const DSM_DSQType DSQ_AuxHtgWtPmpReq = { 660 }; 
const DSM_DSQType DSQ_BattU = { 661 }; 
const DSM_DSQType DSQ_Brk = { 662 }; 
const DSM_DSQType DSQ_BrkACC = { 663 }; 
const DSM_DSQType DSQ_BrkADS = { 664 }; 
const DSM_DSQType DSQ_BrkASP = { 665 }; 
const DSM_DSQType DSQ_BrkAWV2 = { 666 }; 
const DSM_DSQType DSQ_BrkBstLP = { 667 }; 
const DSM_DSQType DSQ_BrkBstLPSt = { 668 }; 
const DSM_DSQType DSQ_BrkBstPrs = { 669 }; 
const DSM_DSQType DSQ_BrkEPBActv = { 670 }; 
const DSM_DSQType DSQ_BrkEPBClsd = { 671 }; 
const DSM_DSQType DSQ_BrkEPBMov = { 672 }; 
const DSM_DSQType DSQ_BrkESPDrvDem = { 673 }; 
const DSM_DSQType DSQ_BrkESPIntvTrq = { 674 }; 
const DSM_DSQType DSQ_BrkEmgcy = { 675 }; 
const DSM_DSQType DSQ_BrkHDCActv = { 676 }; 
const DSM_DSQType DSQ_BrkHDCLmp = { 677 }; 
const DSM_DSQType DSQ_BrkHalt = { 678 }; 
const DSM_DSQType DSQ_BrkHndBrk = { 679 }; 
const DSM_DSQType DSQ_BrkHydAutoHld = { 680 }; 
const DSM_DSQType DSQ_BrkHydHllHld = { 681 }; 
const DSM_DSQType DSQ_BrkMn = { 682 }; 
const DSM_DSQType DSQ_BrkOffrdMode = { 683 }; 
const DSM_DSQType DSQ_BrkRed = { 684 }; 
const DSM_DSQType DSQ_BrkRevDrv = { 685 }; 
const DSM_DSQType DSQ_BrkStCom = { 686 }; 
const DSM_DSQType DSQ_BrkStrtStop = { 687 }; 
const DSM_DSQType DSQ_BrkSys = { 688 }; 
const DSM_DSQType DSQ_BrkWhlDirFrtLeft = { 689 }; 
const DSM_DSQType DSQ_BrkWhlDirFrtRht = { 690 }; 
const DSM_DSQType DSQ_BrkWhlDirRrLeft = { 691 }; 
const DSM_DSQType DSQ_BrkWhlDirRrRht = { 692 }; 
const DSM_DSQType DSQ_BrkWhlIncFrtLeft = { 693 }; 
const DSM_DSQType DSQ_BrkWhlIncFrtRht = { 694 }; 
const DSM_DSQType DSQ_BrkWhlIncRrLeft = { 695 }; 
const DSM_DSQType DSQ_BrkWhlIncRrRht = { 696 }; 
const DSM_DSQType DSQ_BrkpMnCyl = { 697 }; 
const DSM_DSQType DSQ_CEngDsT = { 698 }; 
const DSM_DSQType DSQ_Clth = { 699 }; 
const DSM_DSQType DSQ_ComTrqFrc = { 700 }; 
const DSM_DSQType DSQ_DSMInhibitAlways = { 701 }; 
const DSM_DSQType DSQ_DfftlLimIntv = { 702 }; 
const DSM_DSQType DSQ_DfftlLowRng = { 703 }; 
const DSM_DSQType DSQ_DfftlVLim = { 704 }; 
const DSM_DSQType DSQ_DsplACCDsplErr = { 705 }; 
const DSM_DSQType DSQ_DsplBCM1_02 = { 706 }; 
const DSM_DSQType DSQ_DsplDate = { 707 }; 
const DSM_DSQType DSQ_DsplDoorFrtPasgr = { 708 }; 
const DSM_DSQType DSQ_DsplDoorLckDrv = { 709 }; 
const DSM_DSQType DSQ_DsplDoorRrLeft = { 710 }; 
const DSM_DSQType DSQ_DsplDoorRrRht = { 711 }; 
const DSM_DSQType DSQ_DsplDrvDoor = { 712 }; 
const DSM_DSQType DSQ_DsplDrvDoorAct = { 713 }; 
const DSM_DSQType DSQ_DsplFlTnk = { 714 }; 
const DSM_DSQType DSQ_DsplFlTnkQnt = { 715 }; 
const DSM_DSQType DSQ_DsplHiLine = { 716 }; 
const DSM_DSQType DSQ_DsplHoodNoDeb = { 717 }; 
const DSM_DSQType DSQ_DsplMlg = { 718 }; 
const DSM_DSQType DSQ_DsplMlgDsplUn = { 719 }; 
const DSM_DSQType DSQ_DsplRoofOpn = { 720 }; 
const DSM_DSQType DSQ_DsplSleepCrntSens = { 721 }; 
const DSM_DSQType DSQ_DsplT15Off = { 722 }; 
const DSM_DSQType DSQ_DsplTransptMode = { 723 }; 
const DSM_DSQType DSQ_DsplVehV = { 724 }; 
const DSM_DSQType DSQ_DsplVelInMiles = { 725 }; 
const DSM_DSQType DSQ_DsplVelInMilesDrv = { 726 }; 
const DSM_DSQType DSQ_DsplVelInMilesMFA = { 727 }; 
const DSM_DSQType DSQ_DsplWiper = { 728 }; 
const DSM_DSQType DSQ_EEMACShOff = { 729 }; 
const DSM_DSQType DSQ_EEMFanSwtOn = { 730 }; 
const DSM_DSQType DSQ_EEMIdlDem = { 731 }; 
const DSM_DSQType DSQ_EEMPwrAltDes = { 732 }; 
const DSM_DSQType DSQ_EEMStrtPrms = { 733 }; 
const DSM_DSQType DSQ_EEMStrtStop = { 734 }; 
const DSM_DSQType DSQ_EEMStrtStopBSG = { 735 }; 
const DSM_DSQType DSQ_EEMWtHtrStp = { 736 }; 
const DSM_DSQType DSQ_EnvT = { 737 }; 
const DSM_DSQType DSQ_EpmCaSSigQuality = { 738 }; 
const DSM_DSQType DSQ_EpmReverseRun = { 739 }; 
const DSM_DSQType DSQ_FanPWM = { 740 }; 
const DSM_DSQType DSQ_FlSysFlTnkReq = { 741 }; 
const DSM_DSQType DSQ_FlSysTnkFlpOpn = { 742 }; 
const DSM_DSQType DSQ_FuelP = { 743 }; 
const DSM_DSQType DSQ_FuelT = { 744 }; 
const DSM_DSQType DSQ_GEVCtlTOilCylHd = { 745 }; 
const DSM_DSQType DSQ_GEVlvAgIntkB1 = { 746 }; 
const DSM_DSQType DSQ_GbxAMax = { 747 }; 
const DSM_DSQType DSQ_GbxASTIntv = { 748 }; 
const DSM_DSQType DSQ_GbxAcs = { 749 }; 
const DSM_DSQType DSQ_GbxAuthLosImb = { 750 }; 
const DSM_DSQType DSQ_GbxConvClth = { 751 }; 
const DSM_DSQType DSQ_GbxConvLos = { 752 }; 
const DSM_DSQType DSQ_GbxConvPrt = { 753 }; 
const DSM_DSQType DSQ_GbxDTrqTSC = { 754 }; 
const DSM_DSQType DSQ_GbxEngCod = { 755 }; 
const DSM_DSQType DSQ_GbxFadeOutPhd = { 756 }; 
const DSM_DSQType DSQ_GbxGear = { 757 }; 
const DSM_DSQType DSQ_GbxGearLvr = { 758 }; 
const DSM_DSQType DSQ_GbxHtgReq = { 759 }; 
const DSM_DSQType DSQ_GbxHyb1 = { 760 }; 
const DSM_DSQType DSQ_GbxLimp = { 761 }; 
const DSM_DSQType DSQ_GbxLnchCtl = { 762 }; 
const DSM_DSQType DSQ_GbxNEngPrdc = { 763 }; 
const DSM_DSQType DSQ_GbxNIdlDes = { 764 }; 
const DSM_DSQType DSQ_GbxNTrbn = { 765 }; 
const DSM_DSQType DSQ_GbxOvrRstrtActv = { 766 }; 
const DSM_DSQType DSQ_GbxPreCtl = { 767 }; 
const DSM_DSQType DSQ_GbxPrt = { 768 }; 
const DSM_DSQType DSQ_GbxRevGear = { 769 }; 
const DSM_DSQType DSQ_GbxSailActv = { 770 }; 
const DSM_DSQType DSQ_GbxShft = { 771 }; 
const DSM_DSQType DSQ_GbxShftActv = { 772 }; 
const DSM_DSQType DSQ_GbxSlipStrtSpdIntv = { 773 }; 
const DSM_DSQType DSQ_GbxTIIIntv = { 774 }; 
const DSM_DSQType DSQ_GbxTIILead = { 775 }; 
const DSM_DSQType DSQ_GbxTOil = { 776 }; 
const DSM_DSQType DSQ_GbxTSCIntv = { 777 }; 
const DSM_DSQType DSQ_GbxTSCLead = { 778 }; 
const DSM_DSQType DSQ_GbxTrqAdv = { 779 }; 
const DSM_DSQType DSQ_GbxTrqElmIntv = { 780 }; 
const DSM_DSQType DSQ_GbxTrqFrcAdap = { 781 }; 
const DSM_DSQType DSQ_GbxTrqRat = { 782 }; 
const DSM_DSQType DSQ_IgnT15 = { 783 }; 
const DSM_DSQType DSQ_IgnT50 = { 784 }; 
const DSM_DSQType DSQ_IgnT75 = { 785 }; 
const DSM_DSQType DSQ_InjVlv_DI_CylOk = { 786 }; 
const DSM_DSQType DSQ_IntkAirTIntkMnfld = { 787 }; 
const DSM_DSQType DSQ_IntkAirTSnsr1 = { 788 }; 
const DSM_DSQType DSQ_IntkAirTThrVlvUs = { 789 }; 
const DSM_DSQType DSQ_LAS = { 790 }; 
const DSM_DSQType DSQ_LghtBrkECDRed = { 791 }; 
const DSM_DSQType DSQ_LghtGearRvs = { 792 }; 
const DSM_DSQType DSQ_LghtRr = { 793 }; 
const DSM_DSQType DSQ_LvlSt = { 794 }; 
const DSM_DSQType DSQ_MRly = { 795 }; 
const DSM_DSQType DSQ_OilLvl_lvl = { 796 }; 
const DSM_DSQType DSQ_OilPCtl = { 797 }; 
const DSM_DSQType DSQ_OilSwmpT_t = { 798 }; 
const DSM_DSQType DSQ_OilSwmpT_tADC = { 799 }; 
const DSM_DSQType DSQ_OilSwmpT_tADCStop = { 800 }; 
const DSM_DSQType DSQ_OilSwmpT_tPULS = { 801 }; 
const DSM_DSQType DSQ_OilSwmpT_tPULSStop = { 802 }; 
const DSM_DSQType DSQ_OilSwmpT_tStop = { 803 }; 
const DSM_DSQType DSQ_OilT = { 804 }; 
const DSM_DSQType DSQ_OilTADC = { 805 }; 
const DSM_DSQType DSQ_OilTPULS = { 806 }; 
const DSM_DSQType DSQ_PEnvMeasVld = { 807 }; 
const DSM_DSQType DSQ_PEnvVld = { 808 }; 
const DSM_DSQType DSQ_PEnv_pRaw = { 809 }; 
const DSM_DSQType DSQ_PRail = { 810 }; 
const DSM_DSQType DSQ_PSPActr = { 811 }; 
const DSM_DSQType DSQ_RCSKeyCod = { 812 }; 
const DSM_DSQType DSQ_RCSStrtReq = { 813 }; 
const DSM_DSQType DSQ_RvsRotPred = { 814 }; 
const DSM_DSQType DSQ_SCtPmp2Actr = { 815 }; 
const DSM_DSQType DSQ_SCtPmp2ActrActv = { 816 }; 
const DSM_DSQType DSQ_SCtPmp2Sens = { 817 }; 
const DSM_DSQType DSQ_SLmpCtlShrtTAvrg = { 818 }; 
const DSM_DSQType DSQ_StDa = { 819 }; 
const DSM_DSQType DSQ_StbIntvDCS = { 820 }; 
const DSM_DSQType DSQ_StbIntvESP = { 821 }; 
const DSM_DSQType DSQ_StbIntvESPErr = { 822 }; 
const DSM_DSQType DSQ_StbIntvTCS = { 823 }; 
const DSM_DSQType DSQ_StbIntvVVeh = { 824 }; 
const DSM_DSQType DSQ_StrgWhl = { 825 }; 
const DSM_DSQType DSQ_StrgWhlADS = { 826 }; 
const DSM_DSQType DSQ_StrgWhlTrq = { 827 }; 
const DSM_DSQType DSQ_StrtStopFA = { 828 }; 
const DSM_DSQType DSQ_StrtStopKlsStrt = { 829 }; 
const DSM_DSQType DSQ_StrtStopMnvrAsst = { 830 }; 
const DSM_DSQType DSQ_StrtStopQSP = { 831 }; 
const DSM_DSQType DSQ_StrtStopSwt = { 832 }; 
const DSM_DSQType DSQ_T15TurnOfDly = { 833 }; 
const DSM_DSQType DSQ_TAS = { 834 }; 
const DSM_DSQType DSQ_TDevCenColdStrt = { 835 }; 
const DSM_DSQType DSQ_TrckSysLimReq = { 836 }; 
const DSM_DSQType DSQ_Trlr = { 837 }; 
const DSM_DSQType DSQ_UEGOHeatrPwrOKS1B1 = { 838 }; 
const DSM_DSQType DSQ_UEGOIPmpS1B1 = { 839 }; 
const DSM_DSQType DSQ_UEGOLamS1B1 = { 840 }; 
const DSM_DSQType DSQ_UEGOTCtrlS1B1 = { 841 }; 
const DSM_DSQType DSQ_VehDaStrgWhlPos = { 842 }; 
const DSM_DSQType DSQ_VehPosIncIX = { 843 }; 
const DSM_DSQType DSQ_VehV = { 844 }; 
const DSM_DSQType DSQ_VehVWhlFrtL = { 845 }; 
const DSM_DSQType DSQ_VehVWhlFrtR = { 846 }; 
const DSM_DSQType DSQ_VehVWhlRrL = { 847 }; 
const DSM_DSQType DSQ_VehVWhlRrR = { 848 }; 
const DSM_DSQType DSQ_stAPP = { 849 }; 
const DSM_DSQType DSQ_stAPP1 = { 850 }; 
const DSM_DSQType DSQ_stAPP2 = { 851 }; 
__PRAGMA_USE__dsm__1_5ms__constant__s16__END

/* local inhibited DSQs: Array with local inhibited DSQs for all DSQs */
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
const uint16 DSQ_numDSQLclInh[] = { 
838,  /* number of DSQ, which is local inhibited by DSQ_UEGOTCtrlS1B1[0] */ 
0  /* dummy element */
};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END
/* local inhibited DSQs: Array with start index for each DSQ */
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
const uint16 DSQ_idxOfsDSQLclInh[] = { 
0,        /* Startindex of DSQ_ACCIntv[0] */
0,        /* Startindex of DSQ_ACCSt[0] */
0,        /* Startindex of DSQ_ACClntP[0] */
0,        /* Startindex of DSQ_AMTR[0] */
0,        /* Startindex of DSQ_APPDiaDrft[0] */
0,        /* Startindex of DSQ_APPHiImpdSig1DefDet[0] */
0,        /* Startindex of DSQ_APPHiImpdSig2DefDet[0] */
0,        /* Startindex of DSQ_APPKdLrnActv[0] */
0,        /* Startindex of DSQ_APPPrefilg[0] */
0,        /* Startindex of DSQ_AirCClgDem[0] */
0,        /* Startindex of DSQ_AirCCmprActr[0] */
0,        /* Startindex of DSQ_AirCCmprRedTrq[0] */
0,        /* Startindex of DSQ_AirCHtg[0] */
0,        /* Startindex of DSQ_AirCNIdlDem[0] */
0,        /* Startindex of DSQ_AirCNoHtgPwrDem[0] */
0,        /* Startindex of DSQ_AirCShOffVlvDiag[0] */
0,        /* Startindex of DSQ_AirCStrtStop[0] */
0,        /* Startindex of DSQ_AirCThmMng[0] */
0,        /* Startindex of DSQ_AirCVentLd[0] */
0,        /* Startindex of DSQ_AirCWtPmpReq[0] */
0,        /* Startindex of DSQ_AirbgSeatBeltLckDrv[0] */
0,        /* Startindex of DSQ_AltIOActr[0] */
0,        /* Startindex of DSQ_AltIOLoad[0] */
0,        /* Startindex of DSQ_AuxHtgFlPmpReq[0] */
0,        /* Startindex of DSQ_AuxHtgSt[0] */
0,        /* Startindex of DSQ_AuxHtgWtPmpReq[0] */
0,        /* Startindex of DSQ_BattU[0] */
0,        /* Startindex of DSQ_Brk[0] */
0,        /* Startindex of DSQ_BrkACC[0] */
0,        /* Startindex of DSQ_BrkADS[0] */
0,        /* Startindex of DSQ_BrkASP[0] */
0,        /* Startindex of DSQ_BrkAWV2[0] */
0,        /* Startindex of DSQ_BrkBstLP[0] */
0,        /* Startindex of DSQ_BrkBstLPSt[0] */
0,        /* Startindex of DSQ_BrkBstPrs[0] */
0,        /* Startindex of DSQ_BrkEPBActv[0] */
0,        /* Startindex of DSQ_BrkEPBClsd[0] */
0,        /* Startindex of DSQ_BrkEPBMov[0] */
0,        /* Startindex of DSQ_BrkESPDrvDem[0] */
0,        /* Startindex of DSQ_BrkESPIntvTrq[0] */
0,        /* Startindex of DSQ_BrkEmgcy[0] */
0,        /* Startindex of DSQ_BrkHDCActv[0] */
0,        /* Startindex of DSQ_BrkHDCLmp[0] */
0,        /* Startindex of DSQ_BrkHalt[0] */
0,        /* Startindex of DSQ_BrkHndBrk[0] */
0,        /* Startindex of DSQ_BrkHydAutoHld[0] */
0,        /* Startindex of DSQ_BrkHydHllHld[0] */
0,        /* Startindex of DSQ_BrkMn[0] */
0,        /* Startindex of DSQ_BrkOffrdMode[0] */
0,        /* Startindex of DSQ_BrkRed[0] */
0,        /* Startindex of DSQ_BrkRevDrv[0] */
0,        /* Startindex of DSQ_BrkStCom[0] */
0,        /* Startindex of DSQ_BrkStrtStop[0] */
0,        /* Startindex of DSQ_BrkSys[0] */
0,        /* Startindex of DSQ_BrkWhlDirFrtLeft[0] */
0,        /* Startindex of DSQ_BrkWhlDirFrtRht[0] */
0,        /* Startindex of DSQ_BrkWhlDirRrLeft[0] */
0,        /* Startindex of DSQ_BrkWhlDirRrRht[0] */
0,        /* Startindex of DSQ_BrkWhlIncFrtLeft[0] */
0,        /* Startindex of DSQ_BrkWhlIncFrtRht[0] */
0,        /* Startindex of DSQ_BrkWhlIncRrLeft[0] */
0,        /* Startindex of DSQ_BrkWhlIncRrRht[0] */
0,        /* Startindex of DSQ_BrkpMnCyl[0] */
0,        /* Startindex of DSQ_CEngDsT[0] */
0,        /* Startindex of DSQ_Clth[0] */
0,        /* Startindex of DSQ_ComTrqFrc[0] */
0,        /* Startindex of DSQ_DSMInhibitAlways[0] */
0,        /* Startindex of DSQ_DfftlLimIntv[0] */
0,        /* Startindex of DSQ_DfftlLowRng[0] */
0,        /* Startindex of DSQ_DfftlVLim[0] */
0,        /* Startindex of DSQ_DsplACCDsplErr[0] */
0,        /* Startindex of DSQ_DsplBCM1_02[0] */
0,        /* Startindex of DSQ_DsplDate[0] */
0,        /* Startindex of DSQ_DsplDoorFrtPasgr[0] */
0,        /* Startindex of DSQ_DsplDoorLckDrv[0] */
0,        /* Startindex of DSQ_DsplDoorRrLeft[0] */
0,        /* Startindex of DSQ_DsplDoorRrRht[0] */
0,        /* Startindex of DSQ_DsplDrvDoor[0] */
0,        /* Startindex of DSQ_DsplDrvDoorAct[0] */
0,        /* Startindex of DSQ_DsplFlTnk[0] */
0,        /* Startindex of DSQ_DsplFlTnkQnt[0] */
0,        /* Startindex of DSQ_DsplHiLine[0] */
0,        /* Startindex of DSQ_DsplHoodNoDeb[0] */
0,        /* Startindex of DSQ_DsplMlg[0] */
0,        /* Startindex of DSQ_DsplMlgDsplUn[0] */
0,        /* Startindex of DSQ_DsplRoofOpn[0] */
0,        /* Startindex of DSQ_DsplSleepCrntSens[0] */
0,        /* Startindex of DSQ_DsplT15Off[0] */
0,        /* Startindex of DSQ_DsplTransptMode[0] */
0,        /* Startindex of DSQ_DsplVehV[0] */
0,        /* Startindex of DSQ_DsplVelInMiles[0] */
0,        /* Startindex of DSQ_DsplVelInMilesDrv[0] */
0,        /* Startindex of DSQ_DsplVelInMilesMFA[0] */
0,        /* Startindex of DSQ_DsplWiper[0] */
0,        /* Startindex of DSQ_EEMACShOff[0] */
0,        /* Startindex of DSQ_EEMFanSwtOn[0] */
0,        /* Startindex of DSQ_EEMIdlDem[0] */
0,        /* Startindex of DSQ_EEMPwrAltDes[0] */
0,        /* Startindex of DSQ_EEMStrtPrms[0] */
0,        /* Startindex of DSQ_EEMStrtStop[0] */
0,        /* Startindex of DSQ_EEMStrtStopBSG[0] */
0,        /* Startindex of DSQ_EEMWtHtrStp[0] */
0,        /* Startindex of DSQ_EnvT[0] */
0,        /* Startindex of DSQ_EpmCaSSigQuality[0] */
0,        /* Startindex of DSQ_EpmReverseRun[0] */
0,        /* Startindex of DSQ_FanPWM[0] */
0,        /* Startindex of DSQ_FlSysFlTnkReq[0] */
0,        /* Startindex of DSQ_FlSysTnkFlpOpn[0] */
0,        /* Startindex of DSQ_FuelP[0] */
0,        /* Startindex of DSQ_FuelT[0] */
0,        /* Startindex of DSQ_GEVCtlTOilCylHd[0] */
0,        /* Startindex of DSQ_GEVlvAgIntkB1[0] */
0,        /* Startindex of DSQ_GbxAMax[0] */
0,        /* Startindex of DSQ_GbxASTIntv[0] */
0,        /* Startindex of DSQ_GbxAcs[0] */
0,        /* Startindex of DSQ_GbxAuthLosImb[0] */
0,        /* Startindex of DSQ_GbxConvClth[0] */
0,        /* Startindex of DSQ_GbxConvLos[0] */
0,        /* Startindex of DSQ_GbxConvPrt[0] */
0,        /* Startindex of DSQ_GbxDTrqTSC[0] */
0,        /* Startindex of DSQ_GbxEngCod[0] */
0,        /* Startindex of DSQ_GbxFadeOutPhd[0] */
0,        /* Startindex of DSQ_GbxGear[0] */
0,        /* Startindex of DSQ_GbxGearLvr[0] */
0,        /* Startindex of DSQ_GbxHtgReq[0] */
0,        /* Startindex of DSQ_GbxHyb1[0] */
0,        /* Startindex of DSQ_GbxLimp[0] */
0,        /* Startindex of DSQ_GbxLnchCtl[0] */
0,        /* Startindex of DSQ_GbxNEngPrdc[0] */
0,        /* Startindex of DSQ_GbxNIdlDes[0] */
0,        /* Startindex of DSQ_GbxNTrbn[0] */
0,        /* Startindex of DSQ_GbxOvrRstrtActv[0] */
0,        /* Startindex of DSQ_GbxPreCtl[0] */
0,        /* Startindex of DSQ_GbxPrt[0] */
0,        /* Startindex of DSQ_GbxRevGear[0] */
0,        /* Startindex of DSQ_GbxSailActv[0] */
0,        /* Startindex of DSQ_GbxShft[0] */
0,        /* Startindex of DSQ_GbxShftActv[0] */
0,        /* Startindex of DSQ_GbxSlipStrtSpdIntv[0] */
0,        /* Startindex of DSQ_GbxTIIIntv[0] */
0,        /* Startindex of DSQ_GbxTIILead[0] */
0,        /* Startindex of DSQ_GbxTOil[0] */
0,        /* Startindex of DSQ_GbxTSCIntv[0] */
0,        /* Startindex of DSQ_GbxTSCLead[0] */
0,        /* Startindex of DSQ_GbxTrqAdv[0] */
0,        /* Startindex of DSQ_GbxTrqElmIntv[0] */
0,        /* Startindex of DSQ_GbxTrqFrcAdap[0] */
0,        /* Startindex of DSQ_GbxTrqRat[0] */
0,        /* Startindex of DSQ_IgnT15[0] */
0,        /* Startindex of DSQ_IgnT50[0] */
0,        /* Startindex of DSQ_IgnT75[0] */
0,        /* Startindex of DSQ_InjVlv_DI_CylOk[0] */
0,        /* Startindex of DSQ_IntkAirTIntkMnfld[0] */
0,        /* Startindex of DSQ_IntkAirTSnsr1[0] */
0,        /* Startindex of DSQ_IntkAirTThrVlvUs[0] */
0,        /* Startindex of DSQ_LAS[0] */
0,        /* Startindex of DSQ_LghtBrkECDRed[0] */
0,        /* Startindex of DSQ_LghtGearRvs[0] */
0,        /* Startindex of DSQ_LghtRr[0] */
0,        /* Startindex of DSQ_LvlSt[0] */
0,        /* Startindex of DSQ_MRly[0] */
0,        /* Startindex of DSQ_OilLvl_lvl[0] */
0,        /* Startindex of DSQ_OilPCtl[0] */
0,        /* Startindex of DSQ_OilSwmpT_t[0] */
0,        /* Startindex of DSQ_OilSwmpT_tADC[0] */
0,        /* Startindex of DSQ_OilSwmpT_tADCStop[0] */
0,        /* Startindex of DSQ_OilSwmpT_tPULS[0] */
0,        /* Startindex of DSQ_OilSwmpT_tPULSStop[0] */
0,        /* Startindex of DSQ_OilSwmpT_tStop[0] */
0,        /* Startindex of DSQ_OilT[0] */
0,        /* Startindex of DSQ_OilTADC[0] */
0,        /* Startindex of DSQ_OilTPULS[0] */
0,        /* Startindex of DSQ_PEnvMeasVld[0] */
0,        /* Startindex of DSQ_PEnvVld[0] */
0,        /* Startindex of DSQ_PEnv_pRaw[0] */
0,        /* Startindex of DSQ_PRail[0] */
0,        /* Startindex of DSQ_PSPActr[0] */
0,        /* Startindex of DSQ_RCSKeyCod[0] */
0,        /* Startindex of DSQ_RCSStrtReq[0] */
0,        /* Startindex of DSQ_RvsRotPred[0] */
0,        /* Startindex of DSQ_SCtPmp2Actr[0] */
0,        /* Startindex of DSQ_SCtPmp2ActrActv[0] */
0,        /* Startindex of DSQ_SCtPmp2Sens[0] */
0,        /* Startindex of DSQ_SLmpCtlShrtTAvrg[0] */
0,        /* Startindex of DSQ_StDa[0] */
0,        /* Startindex of DSQ_StbIntvDCS[0] */
0,        /* Startindex of DSQ_StbIntvESP[0] */
0,        /* Startindex of DSQ_StbIntvESPErr[0] */
0,        /* Startindex of DSQ_StbIntvTCS[0] */
0,        /* Startindex of DSQ_StbIntvVVeh[0] */
0,        /* Startindex of DSQ_StrgWhl[0] */
0,        /* Startindex of DSQ_StrgWhlADS[0] */
0,        /* Startindex of DSQ_StrgWhlTrq[0] */
0,        /* Startindex of DSQ_StrtStopFA[0] */
0,        /* Startindex of DSQ_StrtStopKlsStrt[0] */
0,        /* Startindex of DSQ_StrtStopMnvrAsst[0] */
0,        /* Startindex of DSQ_StrtStopQSP[0] */
0,        /* Startindex of DSQ_StrtStopSwt[0] */
0,        /* Startindex of DSQ_T15TurnOfDly[0] */
0,        /* Startindex of DSQ_TAS[0] */
0,        /* Startindex of DSQ_TDevCenColdStrt[0] */
0,        /* Startindex of DSQ_TrckSysLimReq[0] */
0,        /* Startindex of DSQ_Trlr[0] */
0,        /* Startindex of DSQ_UEGOHeatrPwrOKS1B1[0] */
0,        /* Startindex of DSQ_UEGOIPmpS1B1[0] */
0,        /* Startindex of DSQ_UEGOLamS1B1[0] */
0,        /* Startindex of DSQ_UEGOTCtrlS1B1[0] */
1,        /* Startindex of DSQ_VehDaStrgWhlPos[0] */
1,        /* Startindex of DSQ_VehPosIncIX[0] */
1,        /* Startindex of DSQ_VehV[0] */
1,        /* Startindex of DSQ_VehVWhlFrtL[0] */
1,        /* Startindex of DSQ_VehVWhlFrtR[0] */
1,        /* Startindex of DSQ_VehVWhlRrL[0] */
1,        /* Startindex of DSQ_VehVWhlRrR[0] */
1,        /* Startindex of DSQ_stAPP[0] */
1,        /* Startindex of DSQ_stAPP1[0] */
1,        /* Startindex of DSQ_stAPP2[0] */
1/* Endindex */};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END


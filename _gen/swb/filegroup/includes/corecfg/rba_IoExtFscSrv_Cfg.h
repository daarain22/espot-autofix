/*<RBHead>                                                                                           
 *************************************************************************************************** 
 * COPYRIGHT RESERVED, Robert Bosch GmbH. All rights reserved.                                       
 * The reproduction, distribution and utilization of this document as well as the communication of   
 * its contents to others without explicit authorization is prohibited.                              
 * Offenders will be held liable for the payment of damages.                                         
 *                                                                                                   
 * All rights reserved in the event of the grant of a patent, utility model or design.               
 *                                                                                                   
 *************************************************************************************************** 
 </RBHead>*/                                                                                         
                                                                                                     
#ifndef RBA_IOEXTFSCSRV_CFG_H                                                                        
#define RBA_IOEXTFSCSRV_CFG_H                                                                        
                                                                                                     
/*------------------------------------------------------------------------------------------------*/ 
/* This define enable the driver                                                                  */ 
/*------------------------------------------------------------------------------------------------*/ 
#define RBA_IOEXTFSCSRV_ACTIVE                                                                       
                                                                                                     
                                                                                                     
#define RBA_IOEXTFSCSRV_CFG_PERIMON_ENABLE                                   
#define RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE                                     
#define RBA_IOEXTFSCSRV_CFG_DEBUG_SPI_DISABLE                                
#define RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_DISABLE                      
#define RBA_IOEXTFSCSRV_CFG_REGLOCK_ON                                   
#define RBA_IOEXTFSCSRV_CFG_SPIMODE_B                           
#define RBA_IOEXTFSCSRV_CFG_SILICON3325_AC                           
                                                                                                     

/*-----------------------------------------------------------------------------*/ 
/* GENERAL DEVICE Defines                                                      */ 
/*-----------------------------------------------------------------------------*/ 
#define RBA_IOEXTFSCSRV_CFG_DEV_ERROR_DETECT  STD_ON
#define RBA_IOEXTFSCSRV_CFG_VERSION_INFO_API  STD_ON

#define RBA_IOEXTFSCSRV_DEVICE_CLOCK              24u                    
#define RBA_IOEXTFSCSRV_SEQUENCER_CLOCK           6u                 
#define RBA_IOEXTFSCSRV_DEVICE_CLOCK_PRESCALER    4u
#define RBA_IOEXTFSCSRV_NANOSECONDS_PER_TIMERTICK 167uL       
                                                                                         
                                                                                    
                                                                                                     
/**************************************************************************************************
 *  DramBlock: [001][_4Cyl] InjS
 **************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_DRAMBASE_InjS_DEV0CH1_4Cyl                                           0x00 
#define RBA_IOEXTFSCSRV_DRAMSIZE_InjS_DEV0CH1_4Cyl                                           0x2F 

/* relative defines */
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet0_DEV0CH1_4Cyl                                0x00 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet0_BCURH_BCURL_DEV0CH1_4Cyl                    0x00 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet0_BLNGTH_EOC_DEV0CH1_4Cyl                     0x01 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet0_HCURH_HCURL_DEV0CH1_4Cyl                    0x02 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet0_NOFBCYCL_DEV0CH1_4Cyl                       0x03 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet0_PCURH_PCURL_DEV0CH1_4Cyl                    0x04 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet0_PLNGTH_EOC_DEV0CH1_4Cyl                     0x05 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet1_DEV0CH1_4Cyl                                0x06 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet1_BCURH_BCURL_DEV0CH1_4Cyl                    0x06 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet1_BLNGTH_EOC_DEV0CH1_4Cyl                     0x07 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet1_HCURH_HCURL_DEV0CH1_4Cyl                    0x08 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet1_NOFBCYCL_DEV0CH1_4Cyl                       0x09 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet1_PCURH_PCURL_DEV0CH1_4Cyl                    0x0A 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet1_PLNGTH_EOC_DEV0CH1_4Cyl                     0x0B 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet2_DEV0CH1_4Cyl                                0x0C 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet2_BCURH_BCURL_DEV0CH1_4Cyl                    0x0C 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet2_BLNGTH_EOC_DEV0CH1_4Cyl                     0x0D 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet2_HCURH_HCURL_DEV0CH1_4Cyl                    0x0E 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet2_NOFBCYCL_DEV0CH1_4Cyl                       0x0F 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet2_PCURH_PCURL_DEV0CH1_4Cyl                    0x10 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet2_PLNGTH_EOC_DEV0CH1_4Cyl                     0x11 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet3_DEV0CH1_4Cyl                                0x12 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet3_BCURH_BCURL_DEV0CH1_4Cyl                    0x12 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet3_BLNGTH_EOC_DEV0CH1_4Cyl                     0x13 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet3_HCURH_HCURL_DEV0CH1_4Cyl                    0x14 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet3_NOFBCYCL_DEV0CH1_4Cyl                       0x15 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet3_PCURH_PCURL_DEV0CH1_4Cyl                    0x16 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_DSet3_PLNGTH_EOC_DEV0CH1_4Cyl                     0x17 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0_DEV0CH1_4Cyl                                 0x18 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0_DSetSel_DEV0CH1_4Cyl                         0x18 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0_ctAct_DEV0CH1_4Cyl                           0x19 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0_ctDiagInt_DEV0CH1_4Cyl                       0x1A 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0_ctTst_DEV0CH1_4Cyl                           0x1B 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0_tiAct_DEV0CH1_4Cyl                           0x1C 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0Diag_DEV0CH1_4Cyl                             0x1D 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0Diag_Status_DEV0CH1_4Cyl                      0x1D 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0Diag_TestResult1_DEV0CH1_4Cyl                 0x1E 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0Diag_TestResult2_DEV0CH1_4Cyl                 0x1F 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq0Diag_TestResult3_DEV0CH1_4Cyl                 0x20 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1_DEV0CH1_4Cyl                                 0x21 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1_DSetSel_DEV0CH1_4Cyl                         0x21 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1_ctAct_DEV0CH1_4Cyl                           0x22 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1_ctDiagInt_DEV0CH1_4Cyl                       0x23 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1_ctTst_DEV0CH1_4Cyl                           0x24 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1_tiAct_DEV0CH1_4Cyl                           0x25 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1Diag_DEV0CH1_4Cyl                             0x26 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1Diag_Status_DEV0CH1_4Cyl                      0x26 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1Diag_TestResult1_DEV0CH1_4Cyl                 0x27 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1Diag_TestResult2_DEV0CH1_4Cyl                 0x28 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_Seq1Diag_TestResult3_DEV0CH1_4Cyl                 0x29 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_FD1ACTMEASDLY_EOC_DEV0CH1_4Cyl                    0x2A 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_FD1MEASDLY_EOC_DEV0CH1_4Cyl                       0x2B 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_FD1MEASLSOFF_EOC_DEV0CH1_4Cyl                     0x2C 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_FD1SKIP_DEV0CH1_4Cyl                              0x2D 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_InjS_FD2LNGTH_EOC_DEV0CH1_4Cyl                         0x2E 

/* absolute defines */
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet0_DEV0CH1_4Cyl                                0x00 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet0_BCURH_BCURL_DEV0CH1_4Cyl                    0x00 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet0_BLNGTH_EOC_DEV0CH1_4Cyl                     0x01 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet0_HCURH_HCURL_DEV0CH1_4Cyl                    0x02 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet0_NOFBCYCL_DEV0CH1_4Cyl                       0x03 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet0_PCURH_PCURL_DEV0CH1_4Cyl                    0x04 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet0_PLNGTH_EOC_DEV0CH1_4Cyl                     0x05 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet1_DEV0CH1_4Cyl                                0x06 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet1_BCURH_BCURL_DEV0CH1_4Cyl                    0x06 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet1_BLNGTH_EOC_DEV0CH1_4Cyl                     0x07 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet1_HCURH_HCURL_DEV0CH1_4Cyl                    0x08 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet1_NOFBCYCL_DEV0CH1_4Cyl                       0x09 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet1_PCURH_PCURL_DEV0CH1_4Cyl                    0x0A 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet1_PLNGTH_EOC_DEV0CH1_4Cyl                     0x0B 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet2_DEV0CH1_4Cyl                                0x0C 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet2_BCURH_BCURL_DEV0CH1_4Cyl                    0x0C 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet2_BLNGTH_EOC_DEV0CH1_4Cyl                     0x0D 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet2_HCURH_HCURL_DEV0CH1_4Cyl                    0x0E 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet2_NOFBCYCL_DEV0CH1_4Cyl                       0x0F 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet2_PCURH_PCURL_DEV0CH1_4Cyl                    0x10 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet2_PLNGTH_EOC_DEV0CH1_4Cyl                     0x11 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet3_DEV0CH1_4Cyl                                0x12 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet3_BCURH_BCURL_DEV0CH1_4Cyl                    0x12 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet3_BLNGTH_EOC_DEV0CH1_4Cyl                     0x13 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet3_HCURH_HCURL_DEV0CH1_4Cyl                    0x14 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet3_NOFBCYCL_DEV0CH1_4Cyl                       0x15 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet3_PCURH_PCURL_DEV0CH1_4Cyl                    0x16 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_DSet3_PLNGTH_EOC_DEV0CH1_4Cyl                     0x17 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0_DEV0CH1_4Cyl                                 0x18 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0_DSetSel_DEV0CH1_4Cyl                         0x18 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0_ctAct_DEV0CH1_4Cyl                           0x19 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0_ctDiagInt_DEV0CH1_4Cyl                       0x1A 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0_ctTst_DEV0CH1_4Cyl                           0x1B 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0_tiAct_DEV0CH1_4Cyl                           0x1C 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0Diag_DEV0CH1_4Cyl                             0x1D 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0Diag_Status_DEV0CH1_4Cyl                      0x1D 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0Diag_TestResult1_DEV0CH1_4Cyl                 0x1E 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0Diag_TestResult2_DEV0CH1_4Cyl                 0x1F 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq0Diag_TestResult3_DEV0CH1_4Cyl                 0x20 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1_DEV0CH1_4Cyl                                 0x21 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1_DSetSel_DEV0CH1_4Cyl                         0x21 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1_ctAct_DEV0CH1_4Cyl                           0x22 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1_ctDiagInt_DEV0CH1_4Cyl                       0x23 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1_ctTst_DEV0CH1_4Cyl                           0x24 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1_tiAct_DEV0CH1_4Cyl                           0x25 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1Diag_DEV0CH1_4Cyl                             0x26 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1Diag_Status_DEV0CH1_4Cyl                      0x26 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1Diag_TestResult1_DEV0CH1_4Cyl                 0x27 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1Diag_TestResult2_DEV0CH1_4Cyl                 0x28 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_Seq1Diag_TestResult3_DEV0CH1_4Cyl                 0x29 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_FD1ACTMEASDLY_EOC_DEV0CH1_4Cyl                    0x2A 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_FD1MEASDLY_EOC_DEV0CH1_4Cyl                       0x2B 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_FD1MEASLSOFF_EOC_DEV0CH1_4Cyl                     0x2C 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_FD1SKIP_DEV0CH1_4Cyl                              0x2D 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_InjS_FD2LNGTH_EOC_DEV0CH1_4Cyl                         0x2E 

/**************************************************************************************************
 *  DramBlock: [002][_4Cyl] QCV
 **************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_DRAMBASE_QCV_DEV0CH2_4Cyl                                            0x44 
#define RBA_IOEXTFSCSRV_DRAMSIZE_QCV_DEV0CH2_4Cyl                                            0x0F 

/* relative defines */
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_HCURH_HCURL_DEV0CH2_4Cyl                           0x00 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_PCURH_PCURL_DEV0CH2_4Cyl                           0x01 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_PSLNGTH_DEV0CH2_4Cyl                               0x02 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_PWM1HT_DEV0CH2_4Cyl                                0x03 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_PWM2HT_DEV0CH2_4Cyl                                0x04 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_PWM3HT_DEV0CH2_4Cyl                                0x05 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_FWLNGTH_DEV0CH2_4Cyl                               0x06 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_SDLNGTH_DEV0CH2_4Cyl                               0x07 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_CTACT_DEV0CH2_4Cyl                                 0x08 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_CTINTSEQ_DEV0CH2_4Cyl                              0x09 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_CTTST_DEV0CH2_4Cyl                                 0x0A 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_DIAG_RESULT1_DEV0CH2_4Cyl                          0x0B 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_DIAG_RESULT2_DEV0CH2_4Cyl                          0x0C 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_DIAG_RESULT3_DEV0CH2_4Cyl                          0x0D 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_QCV_DIAG_STATUS_DEV0CH2_4Cyl                           0x0E 

/* absolute defines */
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_HCURH_HCURL_DEV0CH2_4Cyl                           0x44 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_PCURH_PCURL_DEV0CH2_4Cyl                           0x45 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_PSLNGTH_DEV0CH2_4Cyl                               0x46 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_PWM1HT_DEV0CH2_4Cyl                                0x47 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_PWM2HT_DEV0CH2_4Cyl                                0x48 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_PWM3HT_DEV0CH2_4Cyl                                0x49 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_FWLNGTH_DEV0CH2_4Cyl                               0x4A 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_SDLNGTH_DEV0CH2_4Cyl                               0x4B 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_CTACT_DEV0CH2_4Cyl                                 0x4C 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_CTINTSEQ_DEV0CH2_4Cyl                              0x4D 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_CTTST_DEV0CH2_4Cyl                                 0x4E 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_DIAG_RESULT1_DEV0CH2_4Cyl                          0x4F 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_DIAG_RESULT2_DEV0CH2_4Cyl                          0x50 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_DIAG_RESULT3_DEV0CH2_4Cyl                          0x51 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_QCV_DIAG_STATUS_DEV0CH2_4Cyl                           0x52 

/**************************************************************************************************
 *  DramBlock: [002][_4Cyl] DCDC
 **************************************************************************************************
 */
#define RBA_IOEXTFSCSRV_DRAMBASE_DCDC_DEV0CH2_4Cyl                                           0x40 
#define RBA_IOEXTFSCSRV_DRAMSIZE_DCDC_DEV0CH2_4Cyl                                           0x04 

/* relative defines */
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_DCDC_CHRGCURR_DEV0CH2_4Cyl                             0x00 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_DCDC_PWMCHRGTMACT_DEV0CH2_4Cyl                         0x01 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_DCDC_PWMCHRGTMDEACT_DEV0CH2_4Cyl                       0x02 
#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_DCDC_SETPNTVOLT_DEV0CH2_4Cyl                           0x03 

/* absolute defines */
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_CHRGCURR_DEV0CH2_4Cyl                             0x40 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_PWMCHRGTMACT_DEV0CH2_4Cyl                         0x41 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_PWMCHRGTMDEACT_DEV0CH2_4Cyl                       0x42 
#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_SETPNTVOLT_DEV0CH2_4Cyl                           0x43 


                                                                                     
                                                                                                     
/* RBA_IOEXTFSCSRV_CFG_H */                                                                          
#endif                                                                                               

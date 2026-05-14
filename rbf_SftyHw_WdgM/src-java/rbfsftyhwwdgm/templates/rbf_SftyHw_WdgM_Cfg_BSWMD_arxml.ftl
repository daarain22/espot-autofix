<?xml version="1.0" encoding="UTF-8"?>
<!--
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2023 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 

-->
<AUTOSAR xmlns="http://autosar.org/schema/r4.0" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xsi:schemaLocation="http://autosar.org/schema/r4.0 AUTOSAR_4-2-2.xsd">
  <AR-PACKAGES>
    <AR-PACKAGE>
      <SHORT-NAME>RB</SHORT-NAME>
      <AR-PACKAGES>
        <AR-PACKAGE>
          <SHORT-NAME>PT</SHORT-NAME>
          <AR-PACKAGES>
            <AR-PACKAGE>
              <SHORT-NAME>rbf_SftyHw_WdgM</SHORT-NAME>
              <CATEGORY>BSWMD</CATEGORY>
              <REFERENCE-BASES>
                <REFERENCE-BASE>
                  <SHORT-LABEL>rbf_SftyHw_WdgM_BSWMD_ReferenceBase_default</SHORT-LABEL>
                  <IS-DEFAULT>true</IS-DEFAULT>
                  <PACKAGE-REF DEST="AR-PACKAGE">/RB/PT/rbf_SftyHw_WdgM</PACKAGE-REF>
                </REFERENCE-BASE>
              </REFERENCE-BASES>
              <AR-PACKAGES>
                <AR-PACKAGE>
                  <SHORT-NAME>BswModuleEntrys</SHORT-NAME>
                  <ELEMENTS>
					<#if Ext_Transition_Final_StrtPt ?has_content>
					<#list 0..(Ext_Transition_Final_StrtPt ?size - 1) as Lists_Check>
					<#assign Ext_Transition_StartPt = Ext_Transition_Final_StrtPt [Lists_Check]>
					<BSW-MODULE-ENTRY>
                      <SHORT-NAME>${Ext_Transition_StartPt}_Start</SHORT-NAME>
                      <LONG-NAME>
                        <L-4 L="EN">This API should support for External Logical Graph.</L-4>
                      </LONG-NAME>
                      <DESC>
                        <L-2 L="EN">Updates the status of Runnable via Checkpoint reached to WdgM.</L-2>
                      </DESC>
                      <IS-REENTRANT>false</IS-REENTRANT>
                      <IS-SYNCHRONOUS>false</IS-SYNCHRONOUS>
                      <CALL-TYPE>SCHEDULED</CALL-TYPE>
                      <EXECUTION-CONTEXT>TASK</EXECUTION-CONTEXT>
                      <SW-SERVICE-IMPL-POLICY>STANDARD</SW-SERVICE-IMPL-POLICY>
                    </BSW-MODULE-ENTRY>
					</#list>
					</#if>  
					<#if Ext_Transition_Final_EndPt ?has_content>
					<#list 0..(Ext_Transition_Final_EndPt ?size - 1) as Lists_Check>
					<#assign Ext_Transition_EndPt = Ext_Transition_Final_EndPt [Lists_Check]>
					<BSW-MODULE-ENTRY>
                      <SHORT-NAME>${Ext_Transition_EndPt}_Return</SHORT-NAME>
                      <LONG-NAME>
                        <L-4 L="EN">This API should support for External Logical Graph.</L-4>
                      </LONG-NAME>
                      <DESC>
                        <L-2 L="EN">Updates the status of Runnable via Checkpoint reached to WdgM.</L-2>
                      </DESC>
                      <IS-REENTRANT>false</IS-REENTRANT>
                      <IS-SYNCHRONOUS>false</IS-SYNCHRONOUS>
                      <CALL-TYPE>SCHEDULED</CALL-TYPE>
                      <EXECUTION-CONTEXT>TASK</EXECUTION-CONTEXT>
                      <SW-SERVICE-IMPL-POLICY>STANDARD</SW-SERVICE-IMPL-POLICY>
                    </BSW-MODULE-ENTRY>
					</#list>
					</#if>
                    <BSW-MODULE-ENTRY>
                      <SHORT-NAME>rbf_SftyHw_WdgM_Mainfunction</SHORT-NAME>
                      <LONG-NAME>
                        <L-4 L="EN">This API should support for Error Handling.</L-4>
                      </LONG-NAME>
                      <DESC>
                        <L-2 L="EN">Based on the global status it should call the error reaction function.</L-2>
                      </DESC>
                      <IS-REENTRANT>false</IS-REENTRANT>
                      <IS-SYNCHRONOUS>false</IS-SYNCHRONOUS>
                      <CALL-TYPE>SCHEDULED</CALL-TYPE>
                      <EXECUTION-CONTEXT>TASK</EXECUTION-CONTEXT>
                      <SW-SERVICE-IMPL-POLICY>STANDARD</SW-SERVICE-IMPL-POLICY>
                    </BSW-MODULE-ENTRY>
                  </ELEMENTS>
                </AR-PACKAGE>
                <AR-PACKAGE>
                  <SHORT-NAME>BswModuleDescriptions</SHORT-NAME>
                  <ELEMENTS>
                    <BSW-MODULE-DESCRIPTION>
                      <SHORT-NAME>rbf_SftyHw_WdgM</SHORT-NAME>
                      <LONG-NAME>
                        <L-4 L="EN">External Logical Supervision</L-4>
                      </LONG-NAME>
                      <CATEGORY>BSW_MODULE</CATEGORY>
                      <MODULE-ID>255</MODULE-ID>
                      <PROVIDED-ENTRYS>
					  <#if Ext_Transition_Final_StrtPt?has_content>
                      <#list 0..(Ext_Transition_Final_StrtPt ?size - 1) as Lists_Check>
                      <#assign Ext_Transition_StartPt = Ext_Transition_Final_StrtPt [Lists_Check]>
                        <BSW-MODULE-ENTRY-REF-CONDITIONAL>
                          <BSW-MODULE-ENTRY-REF DEST="BSW-MODULE-ENTRY">BswModuleEntrys/${Ext_Transition_StartPt}_Start</BSW-MODULE-ENTRY-REF>
                        </BSW-MODULE-ENTRY-REF-CONDITIONAL>
					  </#list>
					  </#if>
					  <#if Ext_Transition_Final_EndPt ?has_content>
					  <#list 0..(Ext_Transition_Final_EndPt ?size - 1) as Lists_Check>
					  <#assign Ext_Transition_EndPt = Ext_Transition_Final_EndPt [Lists_Check]>
                        <BSW-MODULE-ENTRY-REF-CONDITIONAL>
                          <BSW-MODULE-ENTRY-REF DEST="BSW-MODULE-ENTRY">BswModuleEntrys/${Ext_Transition_EndPt}_Return</BSW-MODULE-ENTRY-REF>
                        </BSW-MODULE-ENTRY-REF-CONDITIONAL>
					  </#list>
					  </#if>
                        <BSW-MODULE-ENTRY-REF-CONDITIONAL>
                          <BSW-MODULE-ENTRY-REF DEST="BSW-MODULE-ENTRY">BswModuleEntrys/rbf_SftyHw_WdgM_Mainfunction</BSW-MODULE-ENTRY-REF>
                        </BSW-MODULE-ENTRY-REF-CONDITIONAL>
                      </PROVIDED-ENTRYS>
                      <INTERNAL-BEHAVIORS>
                        <BSW-INTERNAL-BEHAVIOR>
                          <SHORT-NAME>BswInternalBehavior</SHORT-NAME>
                          <ENTITYS>
						  <#if Ext_Transition_Final_StrtPt?has_content>
						  <#list 0..(Ext_Transition_Final_StrtPt ?size - 1) as Lists_Check>
                          <#assign Ext_Transition_StartPt = Ext_Transition_Final_StrtPt [Lists_Check]>  
                            <BSW-SCHEDULABLE-ENTITY>
                              <SHORT-NAME>SE_${Ext_Transition_StartPt}_Start</SHORT-NAME>
                              <IMPLEMENTED-ENTRY-REF DEST="BSW-MODULE-ENTRY">BswModuleEntrys/${Ext_Transition_StartPt}_Start</IMPLEMENTED-ENTRY-REF>
                            </BSW-SCHEDULABLE-ENTITY>
                          </#list>
					      </#if>
						  <#if Ext_Transition_Final_EndPt ?has_content>
						  <#list 0..(Ext_Transition_Final_EndPt ?size - 1) as Lists_Check>
					      <#assign Ext_Transition_EndPt = Ext_Transition_Final_EndPt [Lists_Check]>  
                            <BSW-SCHEDULABLE-ENTITY>
                              <SHORT-NAME>SE_${Ext_Transition_EndPt}_Return</SHORT-NAME>
                              <IMPLEMENTED-ENTRY-REF DEST="BSW-MODULE-ENTRY">BswModuleEntrys/${Ext_Transition_EndPt}_Return</IMPLEMENTED-ENTRY-REF>
                            </BSW-SCHEDULABLE-ENTITY>
						  </#list>
					      </#if>
                            <BSW-SCHEDULABLE-ENTITY>
                              <SHORT-NAME>SE_rbf_SftyHw_WdgM_Mainfunction</SHORT-NAME>
                              <IMPLEMENTED-ENTRY-REF DEST="BSW-MODULE-ENTRY">BswModuleEntrys/rbf_SftyHw_WdgM_Mainfunction</IMPLEMENTED-ENTRY-REF>
                            </BSW-SCHEDULABLE-ENTITY>
                          </ENTITYS>
                          <EVENTS>
						  <#if Ext_Transition_Final_StrtPt?has_content>
						  <#list 0..(Ext_Transition_Final_StrtPt ?size - 1) as Lists_Check>
						  <#if Ext_Transition_Final_TE_Start_List?has_content>
						  <#if Lists_Check < Ext_Transition_Final_TE_Start_List ?size>
                          <#assign Ext_Transition_StartPt = Ext_Transition_Final_StrtPt [Lists_Check]> 
                          <#assign Ext_Transition_TEStart = Ext_Transition_Final_TE_Start_List [Lists_Check]> 
                          <#assign TE_roundedValue = Ext_Transition_TEStart ?string("0.0000")>
                            <BSW-TIMING-EVENT>
                              <SHORT-NAME>TE_${Ext_Transition_StartPt}_Start</SHORT-NAME>
                              <STARTS-ON-EVENT-REF DEST="BSW-SCHEDULABLE-ENTITY">BswModuleDescriptions/rbf_SftyHw_WdgM/BswInternalBehavior/SE_${Ext_Transition_StartPt}_Start</STARTS-ON-EVENT-REF>
                              <PERIOD>${TE_roundedValue}</PERIOD>
                            </BSW-TIMING-EVENT>
                          </#if>
                          </#if>
						  </#list>
					      </#if>
						  <#if Ext_Transition_Final_EndPt ?has_content>
						  <#list 0..(Ext_Transition_Final_EndPt ?size - 1) as Lists_Check>
						  <#if Ext_Transition_Final_TE_End_List?has_content>
                          <#if Lists_Check < Ext_Transition_Final_TE_End_List ?size>
					      <#assign Ext_Transition_EndPt = Ext_Transition_Final_EndPt [Lists_Check]>
					      <#assign Ext_Transition_TEEnd = Ext_Transition_Final_TE_End_List [Lists_Check]>
					      <#assign TE_roundedValue = Ext_Transition_TEEnd ?string("0.0000")>
                            <BSW-TIMING-EVENT>
                              <SHORT-NAME>TE_${Ext_Transition_EndPt}_Return</SHORT-NAME>
                              <STARTS-ON-EVENT-REF DEST="BSW-SCHEDULABLE-ENTITY">BswModuleDescriptions/rbf_SftyHw_WdgM/BswInternalBehavior/SE_${Ext_Transition_EndPt}_Return</STARTS-ON-EVENT-REF>
                              <PERIOD>${TE_roundedValue}</PERIOD>
                            </BSW-TIMING-EVENT>
                          </#if>
                          </#if>
						  </#list>
					      </#if>
                            <BSW-TIMING-EVENT>
                              <SHORT-NAME>TE_rbf_SftyHw_WdgM_Mainfunction</SHORT-NAME>
                              <STARTS-ON-EVENT-REF DEST="BSW-SCHEDULABLE-ENTITY">BswModuleDescriptions/rbf_SftyHw_WdgM/BswInternalBehavior/SE_rbf_SftyHw_WdgM_Mainfunction</STARTS-ON-EVENT-REF>
                              <PERIOD>0.01</PERIOD>
                            </BSW-TIMING-EVENT>
                          </EVENTS>
                        </BSW-INTERNAL-BEHAVIOR>
                      </INTERNAL-BEHAVIORS>
                    </BSW-MODULE-DESCRIPTION>
                  </ELEMENTS>
                </AR-PACKAGE>
                <AR-PACKAGE>
                  <SHORT-NAME>BswImplementations</SHORT-NAME>
                  <ELEMENTS>
                    <BSW-IMPLEMENTATION>
                      <SHORT-NAME>rbf_SftyHw_WdgM</SHORT-NAME>
                      <CODE-DESCRIPTORS>
                        <CODE>
                          <SHORT-NAME>CodeDescriptor</SHORT-NAME>
                          <ARTIFACT-DESCRIPTORS>
                            <AUTOSAR-ENGINEERING-OBJECT>
                              <SHORT-LABEL>ArEngObj</SHORT-LABEL>
                              <CATEGORY>SWSRC</CATEGORY>
                            </AUTOSAR-ENGINEERING-OBJECT>
                          </ARTIFACT-DESCRIPTORS>
                        </CODE>
                      </CODE-DESCRIPTORS>
                      <PROGRAMMING-LANGUAGE>C</PROGRAMMING-LANGUAGE>
                      <RESOURCE-CONSUMPTION>
                        <SHORT-NAME>rbf_SftyHw_WdgM_ResourceConsumption</SHORT-NAME>
                        <MEMORY-SECTIONS>
                          <MEMORY-SECTION>
                            <SHORT-NAME>RBF_SFTYHW_WDGM_CODE</SHORT-NAME>
                            <PREFIX-REF DEST="SECTION-NAME-PREFIX">BswImplementations/rbf_SftyHw_WdgM/rbf_SftyHw_WdgM_ResourceConsumption/RBF_SFTYHW_WDGM</PREFIX-REF>
                            <SW-ADDRMETHOD-REF DEST="SW-ADDR-METHOD">/RB/RBA/Common/CentralElements/SwAddrMethods/CODE</SW-ADDRMETHOD-REF>
                            <SYMBOL>CODE</SYMBOL>
                          </MEMORY-SECTION>
                          <MEMORY-SECTION>
                            <SHORT-NAME>RBF_SFTYHW_WDGM_CODE_SLOW</SHORT-NAME>
                            <PREFIX-REF DEST="SECTION-NAME-PREFIX">BswImplementations/rbf_SftyHw_WdgM/rbf_SftyHw_WdgM_ResourceConsumption/RBF_SFTYHW_WDGM</PREFIX-REF>
                            <SW-ADDRMETHOD-REF DEST="SW-ADDR-METHOD">/RB/RBA/Common/CentralElements/SwAddrMethods/CODE_SLOW</SW-ADDRMETHOD-REF>
                            <SYMBOL>CODE_SLOW</SYMBOL>
                          </MEMORY-SECTION>
                        </MEMORY-SECTIONS>
                        <SECTION-NAME-PREFIXS>
                          <SECTION-NAME-PREFIX>
                            <SHORT-NAME>rbf_SftyHw_WdgM</SHORT-NAME>
                            <SYMBOL>rbf_SftyHw_WdgM</SYMBOL>
                          </SECTION-NAME-PREFIX>
                          <SECTION-NAME-PREFIX>
                            <SHORT-NAME>RBF_SFTYHW_WDGM</SHORT-NAME>
                            <SYMBOL>RBF_SFTYHW_WDGM</SYMBOL>
                          </SECTION-NAME-PREFIX>
                        </SECTION-NAME-PREFIXS>
                      </RESOURCE-CONSUMPTION>
                      <SW-VERSION>10.0.0</SW-VERSION>
                      <AR-RELEASE-VERSION>4.5.0</AR-RELEASE-VERSION>
                      <BEHAVIOR-REF DEST="BSW-INTERNAL-BEHAVIOR">BswModuleDescriptions/rbf_SftyHw_WdgM/BswInternalBehavior</BEHAVIOR-REF>
                    </BSW-IMPLEMENTATION>
                  </ELEMENTS>
                </AR-PACKAGE>
              </AR-PACKAGES>
            </AR-PACKAGE>
          </AR-PACKAGES>
        </AR-PACKAGE>
      </AR-PACKAGES>
    </AR-PACKAGE>
  </AR-PACKAGES>
</AUTOSAR>


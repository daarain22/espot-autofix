#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
package epm_msr_gen_template;

my $Template =
{
  'MSRSW' =>
  '<?xml version="1.0" encoding="ISO-8859-1"?>
    <!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN"
    "msrsw_v222_rb17.xml.dtd">
    <MSRSW>
      <SHORT-NAME>##MSRSW-SHORT-NAME##</SHORT-NAME>
      <CATEGORY>##MSRSW-CATEGORY##</CATEGORY>
      <ADMIN-DATA>
        <LANGUAGE>en</LANGUAGE>
        <DOC-REVISIONS>
          <DOC-REVISION>
            <DATE>##DATE##</DATE>
          </DOC-REVISION>
        </DOC-REVISIONS>
      </ADMIN-DATA>
      <SW-SYSTEMS>
        <SW-SYSTEM ID="##SW-SYSTEM-ID##">
           <LONG-NAME>EDC/ME(D)17</LONG-NAME>
           <SHORT-NAME>MEDC17</SHORT-NAME>
           <SW-DATA-DICTIONARY-SPEC>
             <SW-CALPRMS>
              <!--SW-CALPRM-->
             </SW-CALPRMS>
             <SW-SYSTEMCONSTS>
               <!--SW-SYSTEMCONST-->
             </SW-SYSTEMCONSTS>
             <SW-COMPU-METHODS>
              <!--SW-COMPU-METHOD-->
             </SW-COMPU-METHODS>
             <SW-DATA-CONSTRS>
               <!--SW-DATA-CONSTR-->
             </SW-DATA-CONSTRS>
           </SW-DATA-DICTIONARY-SPEC>
           <SW-COMPONENT-SPEC>
             <SW-COMPONENTS>
               <SW-FEATURE ID="##SW-FEATURE-ID##">
                 <SHORT-NAME>##SW-FEATURE-SHORT-NAME##</SHORT-NAME>
                 <CATEGORY>##SW-FEATURE-CATEGORY##</CATEGORY>
                 <SW-FEATURE-VARIANT>
                   <SHORT-NAME>##SW-FEATURE-UNIQUE-NAME##</SHORT-NAME>
                 </SW-FEATURE-VARIANT>
                 <SW-FEATURE-DEF></SW-FEATURE-DEF>
                 <SW-FEATURE-OWNED-ELEMENTS>
                   <SW-FEATURE-ELEMENTS>
                     <SW-CALPRM-REFS>
                       <!--OWNED-SW-CALPRM-REF-->
                     </SW-CALPRM-REFS>
                     <SW-COMPU-METHOD-REFS>
                       <!--OWNED-SW-COMPU-METHOD-REF-->
                     </SW-COMPU-METHOD-REFS>
                     <SW-DATA-CONSTR-REFS>
                       <!--OWNED-SW-DATA-CONSTR-REF-->
                     </SW-DATA-CONSTR-REFS>
                     <SW-SERVICE-REFS>
                       <!--OWNED-SW-SERVICE-REF-->
                     </SW-SERVICE-REFS>
                     <SW-SYSTEMCONST-REFS>
                       <!--OWNED-SW-SYSTEMCONST-REF-->
                     </SW-SYSTEMCONST-REFS>
                     <SW-VARIABLE-REFS>
                       <!--OWNED-SW-VARIABLE-REF-->
                     </SW-VARIABLE-REFS>
                   </SW-FEATURE-ELEMENTS>
                 </SW-FEATURE-OWNED-ELEMENTS>
                 <SW-FEATURE-INTERFACES>
                   <SW-FEATURE-INTERFACE ID="##SW-FEATURE-INTERFACE-ID##">
                     <SHORT-NAME>##SW-FEATURE-INTERFACE-SHORT-NAME-EX##</SHORT-NAME>
                     <CATEGORY>EXPORT</CATEGORY>
                       <SW-INTERFACE-EXPORTS>
                         <SW-INTERFACE-EXPORT>
                           <SW-FEATURE-ELEMENTS>
                             <SW-CALPRM-REFS>
                               <!--EXPORTED-SW-CALPRM-REF-->
                             </SW-CALPRM-REFS>
                             <SW-COMPU-METHOD-REFS>
                               <!--EXPORTED-SW-COMPU-METHOD-REF-->
                             </SW-COMPU-METHOD-REFS>
                             <SW-DATA-CONSTR-REFS>
                               <!--EXPORTED-SW-DATA-CONSTR-REF-->
                             </SW-DATA-CONSTR-REFS>
                             <SW-SERVICE-REFS>
                               <!--EXPORTED-SW-SERVICE-REF-->
                             </SW-SERVICE-REFS>
                             <SW-SYSTEMCONST-REFS>
                               <!--EXPORTED-SW-SYSTEMCONST-REF-->
                             </SW-SYSTEMCONST-REFS>
                             <SW-VARIABLE-REFS>
                               <!--EXPORTED-SW-VARIABLE-REF-->
                             </SW-VARIABLE-REFS>
                          </SW-FEATURE-ELEMENTS>
                        </SW-INTERFACE-EXPORT>
                      </SW-INTERFACE-EXPORTS>
                    </SW-FEATURE-INTERFACE>
                    <SW-FEATURE-INTERFACE>
                     <SHORT-NAME>##SW-FEATURE-INTERFACE-SHORT-NAME-IM##</SHORT-NAME>
                     <CATEGORY>IMPORT</CATEGORY>
                       <SW-INTERFACE-IMPORTS>
                         <SW-INTERFACE-IMPORT>
                           <SW-FEATURE-ELEMENTS>
                             <SW-CALPRM-REFS>
                               <!--IMPORTED-SW-CALPRM-REF-->
                             </SW-CALPRM-REFS>
                             <SW-COMPU-METHOD-REFS>
                               <!--IMPORTED-SW-COMPU-METHOD-REF-->
                             </SW-COMPU-METHOD-REFS>
                             <SW-DATA-CONSTR-REFS>
                               <!--IMPORTED-SW-DATA-CONSTR-REF-->
                             </SW-DATA-CONSTR-REFS>
                             <SW-SERVICE-REFS>
                               <!--IMPORTED-SW-SERVICE-REF-->
                             </SW-SERVICE-REFS>
                             <SW-SYSTEMCONST-REFS>
                               <!--IMPORTED-SW-SYSTEMCONST-REF-->
                             </SW-SYSTEMCONST-REFS>
                             <SW-VARIABLE-REFS>
                               <!--IMPORTED-SW-VARIABLE-REF-->
                             </SW-VARIABLE-REFS>
                          </SW-FEATURE-ELEMENTS>
                        </SW-INTERFACE-IMPORT>
                      </SW-INTERFACE-IMPORTS>

                    </SW-FEATURE-INTERFACE>
                 </SW-FEATURE-INTERFACES>
               </SW-FEATURE>
             </SW-COMPONENTS>
           </SW-COMPONENT-SPEC>
           <SW-INSTANCE-SPEC>
           <SW-INSTANCE-TREE ID="##SW-INSTANCE-TREE-ID##">
             <LONG-NAME>##SW-INSTANCE-TREE-LONG-NAME##</LONG-NAME>
             <SHORT-NAME>MEDC17</SHORT-NAME>
             <CATEGORY>##SW-INSTANCE-TREE-CATEGORY##</CATEGORY>
             <!--SW-INSTANCE-->
           </SW-INSTANCE-TREE>
           </SW-INSTANCE-SPEC>
         </SW-SYSTEM>
      </SW-SYSTEMS>
    </MSRSW>',

  'SW-DATA-CONSTR' =>
  '<SW-DATA-CONSTR ID="##SW-DATA-CONSTR-ID##">
     <LONG-NAME>##SW-DATA-CONSTR-LONG-NAME##</LONG-NAME>
     <SHORT-NAME>##SW-DATA-CONSTR-SHORT-NAME##</SHORT-NAME>
     <SW-DATA-CONSTR-RULE>
       <SW-CONSTR-LEVEL>0</SW-CONSTR-LEVEL>
       <SW-INTERNAL-CONSTRS>
         <SW-SCALE-CONSTRS>
           <SW-SCALE-CONSTR>
             <LOWER-LIMIT>##SW-DATA-CONSTR-SCALE-LOWER-LIMIT##</LOWER-LIMIT>
             <UPPER-LIMIT>##SW-DATA-CONSTR-SCALE-UPPER-LIMIT##</UPPER-LIMIT>
           </SW-SCALE-CONSTR>
         </SW-SCALE-CONSTRS>
       </SW-INTERNAL-CONSTRS>
    </SW-DATA-CONSTR-RULE>
  </SW-DATA-CONSTR>
  <!--SW-DATA-CONSTR-->',

  'SW-SYSTEMCONST' =>
  '<SW-SYSTEMCONST ID="##SW-SYSTEMCONST-ID##">
     <LONG-NAME>##SW-SYSTEMCONST-LONG-NAME##</LONG-NAME>
     <SHORT-NAME>##SW-SYSTEMCONST-SHORT-NAME##</SHORT-NAME>
     <CATEGORY>STABLE</CATEGORY>
     <!--SW-VALUES-CODED-->
     <!--SW-VALUES-PHYS-->
     <SW-DATA-DEF-PROPS>
       <SW-BASE-TYPE-REF>##SW-SYSTEMCONST-BASE-TYPE-REF##</SW-BASE-TYPE-REF>
       <SW-CALIBRATION-ACCESS>##SW-SYSTEMCONST-CALIBRATION-ACCESS##</SW-CALIBRATION-ACCESS>
       <SW-COMPU-METHOD-REF>##SW-SYSTEMCONST-COMPU-METHOD-REF##</SW-COMPU-METHOD-REF>
    </SW-DATA-DEF-PROPS>
  </SW-SYSTEMCONST>
  <!--SW-SYSTEMCONST-->',

  'SW-VALUES-CODED' =>
  '<SW-VALUES-CODED>##SW-SYSTEMCONST-VALUE-CODED##</SW-VALUES-CODED>',

  'SW-VALUES-PHYS' =>
  '<SW-VALUES-PHYS>##SW-SYSTEMCONST-VALUE-PHYS##</SW-VALUES-PHYS>',

  'SW-CALPRM' =>
  '<SW-CALPRM ID="##SW-CALPRM-ID##">
     <LONG-NAME>##SW-CALPRM-LONG-NAME##</LONG-NAME>
     <SHORT-NAME>##SW-CALPRM-SHORT-NAME##</SHORT-NAME>
     <CATEGORY>##CATEGORY##</CATEGORY>
     <SW-DATA-DEF-PROPS>
       <SW-ADDR-METHOD-REF>##SW-CALPRM-ADDR-METHOD-REF##</SW-ADDR-METHOD-REF>
       <SW-BASE-TYPE-REF>##SW-CALPRM-BASE-TYPE-REF##</SW-BASE-TYPE-REF>
       <SW-CALIBRATION-ACCESS>##SW-CALPRM-CALIBRATION-ACCESS##</SW-CALIBRATION-ACCESS>
       <SW-CALPRM-AXIS-SET>
         <SW-CALPRM-AXIS>
           <SW-AXIS-INDEX>##SW-CALPRM-AXIS-INDEX##</SW-AXIS-INDEX>
           <SW-AXIS-INDIVIDUAL>
             <SW-AXIS-GENERIC>
               <SW-AXIS-TYPE-REF>##SW-CALPRM-AXIS-TYPE-REF##</SW-AXIS-TYPE-REF>
               <SW-NUMBER-OF-AXIS-POINTS>##SW-CALPRM-NUMBER-OF-AXIS-POINTS##</SW-NUMBER-OF-AXIS-POINTS>
             </SW-AXIS-GENERIC>
           </SW-AXIS-INDIVIDUAL>
         </SW-CALPRM-AXIS>
       </SW-CALPRM-AXIS-SET>
       <SW-CODE-SYNTAX-REF>##SW-CALPRM-CODE-SYNTAX-REF##</SW-CODE-SYNTAX-REF>
       <SW-COMPU-METHOD-REF>##SW-CALPRM-COMPU-METHOD-REF##</SW-COMPU-METHOD-REF>
       <SW-RECORD-LAYOUT-REF>##SW-CALPRM-RECORD-LAYOUT-REF##</SW-RECORD-LAYOUT-REF>
     </SW-DATA-DEF-PROPS>
   </SW-CALPRM>
   <!--SW-CALPRM-->',



  'OWNED-SW-CALPRM-REF' =>
  '<SW-CALPRM-REF>##SW-CALPRM-REF-CALPRM-REF##</SW-CALPRM-REF>
  <!--OWNED-SW-CALPRM-REF-->',

  'OWNED-SW-COMPU-METHOD-REF' =>
  '<SW-COMPU-METHOD-REF>##SW-COMPU-METHOD-REF##</SW-COMPU-METHOD-REF>
  <!--OWNED-SW-COMPU-METHOD-REF-->',

  'OWNED-SW-DATA-CONSTR-REF' =>
  '<SW-DATA-CONSTR-REF>##SW-DATA-CONSTR-REF##</SW-DATA-CONSTR-REF>
  <!--OWNED-SW-DATA-CONSTR-REF-->',

  'OWNED-SW-SERVICE-REF' =>
  '<SW-SERVICE-REF>##SW-SERVICE-REF##</SW-SERVICE-REF>
  <!--OWNED-SW-SERVICE-REF-->',

  'OWNED-SW-SYSTEMCONST-REF' =>
  '<SW-SYSTEMCONST-REF>##SW-SYSTEMCONST-REF##</SW-SYSTEMCONST-REF>
  <!--OWNED-SW-SYSTEMCONST-REF-->',

  'OWNED-SW-VARIABLE-REF' =>
  '<SW-VARIABLE-REF>##SW-VARIABLE-REF##</SW-VARIABLE-REF>
  <!--OWNED-SW-VARIABLE-REF-->',

    'EXPORTED-SW-CALPRM-REF' =>
  '<SW-CALPRM-REF>##SW-CALPRM-REF-CALPRM-REF##</SW-CALPRM-REF>
  <!--EXPORTED-SW-CALPRM-REF-->',

  'EXPORTED-SW-COMPU-METHOD-REF' =>
  '<SW-COMPU-METHOD-REF>##SW-COMPU-METHOD-REF##</SW-COMPU-METHOD-REF>
  <!--EXPORTED-SW-COMPU-METHOD-REF-->',

  'EXPORTED-SW-DATA-CONSTR-REF' =>
  '<SW-DATA-CONSTR-REF>##SW-DATA-CONSTR-REF##</SW-DATA-CONSTR-REF>
  <!--EXPORTED-SW-DATA-CONSTR-REF-->',

  'EXPORTED-SW-SERVICE-REF' =>
  '<SW-SERVICE-REF>##SW-SERVICE-REF##</SW-SERVICE-REF>
  <!--EXPORTED-SW-SERVICE-REF-->',

  'EXPORTED-SW-SYSTEMCONST-REF' =>
  '<SW-SYSTEMCONST-REF>##SW-SYSTEMCONST-REF##</SW-SYSTEMCONST-REF>
  <!--EXPORTED-SW-SYSTEMCONST-REF-->',

  'EXPORTED-SW-VARIABLE-REF' =>
  '<SW-VARIABLE-REF>##SW-VARIABLE-REF##</SW-VARIABLE-REF>
  <!--EXPORTED-SW-VARIABLE-REF-->',


    'IMPORTED-SW-CALPRM-REF' =>
  '<SW-CALPRM-REF>##SW-CALPRM-REF-CALPRM-REF##</SW-CALPRM-REF>
  <!--IMPORTED-SW-CALPRM-REF-->',

  'IMPORTED-SW-COMPU-METHOD-REF' =>
  '<SW-COMPU-METHOD-REF>##SW-COMPU-METHOD-REF##</SW-COMPU-METHOD-REF>
  <!--IMPORTED-SW-COMPU-METHOD-REF-->',

  'IMPORTED-SW-DATA-CONSTR-REF' =>
  '<SW-DATA-CONSTR-REF>##SW-DATA-CONSTR-REF##</SW-DATA-CONSTR-REF>
  <!--IMPORTED-SW-DATA-CONSTR-REF-->',

  'IMPORTED-SW-SERVICE-REF' =>
  '<SW-SERVICE-REF>##SW-SERVICE-REF##</SW-SERVICE-REF>
  <!--IMPORTED-SW-SERVICE-REF-->',

  'IMPORTED-SW-SYSTEMCONST-REF' =>
  '<SW-SYSTEMCONST-REF>##SW-SYSTEMCONST-REF##</SW-SYSTEMCONST-REF>
  <!--IMPORTED-SW-SYSTEMCONST-REF-->',

  'IMPORTED-SW-VARIABLE-REF' =>
  '<SW-VARIABLE-REF>##SW-VARIABLE-REF##</SW-VARIABLE-REF>
  <!--IMPORTED-SW-VARIABLE-REF-->',


  'SW-COMPU-METHOD' =>
  '<SW-COMPU-METHOD ID="##SW-COMPU-METHOD-ID##">
     <LONG-NAME>##SW-COMPU-METHOD-LONG-NAME##</LONG-NAME>
     <SHORT-NAME>##SW-COMPU-METHOD-SHORT-NAME##</SHORT-NAME>
     <CATEGORY>##SW-COMPU-METHOD-CATEGORY##</CATEGORY>
     <SW-UNIT-REF>##SW-COMPU-METHOD-UNIT-REF##</SW-UNIT-REF>
     <!--SW-COMPU-PHYS-TO-INTERNAL-->
     <!--SW-COMPU-INTERNAL-TO-PHYS-->
   </SW-COMPU-METHOD>
   <!--SW-COMPU-METHOD-->',

  'SW-COMPU-PHYS-TO-INTERNAL' =>
  '<SW-COMPU-PHYS-TO-INTERNAL>
    <SW-COMPU-SCALES>
      <!--SW-COMPU-SCALE-->
    </SW-COMPU-SCALES>
  </SW-COMPU-PHYS-TO-INTERNAL>
  <!--SW-COMPU-PHYS-TO-INTERNAL-->',

  'SW-COMPU-INTERNAL-TO-PHYS' =>
  '<SW-COMPU-INTERNAL-TO-PHYS>
    <SW-COMPU-SCALES>
      <!--SW-COMPU-SCALE-->
    </SW-COMPU-SCALES>
  </SW-COMPU-INTERNAL-TO-PHYS>
  <!--SW-COMPU-INTERNAL-TO-PHYS-->',

  'SW-COMPU-SCALE' =>
  '<SW-COMPU-SCALE>
     <!--LOWER-LIMIT-->
     <!--UPPER-LIMIT-->
     <!--SW-COMPU-RATIONAL-COEFFS-->
     <!--SW-COMPU-CONST-->
   </SW-COMPU-SCALE>
   <!--SW-COMPU-SCALE-->',

  'LOWER-LIMIT' =>
  '<LOWER-LIMIT INTERVAL-TYPE="CLOSED">##LOWER-LIMIT-VALUE##</LOWER-LIMIT>',

  'UPPER-LIMIT' =>
  '<UPPER-LIMIT INTERVAL-TYPE="CLOSED">##UPPER-LIMIT-VALUE##</UPPER-LIMIT>',

  'SW-COMPU-CONST' =>
  '<SW-COMPU-CONST>##SW-COMPU-CONST-VALUE##</SW-COMPU-CONST>',

  'SW-COMPU-RATIONAL-COEFFS' =>
  '<SW-COMPU-RATIONAL-COEFFS>
    <SW-COMPU-NUMERATOR>##SW-COMPU-RATIONAL-COEFFS-NUMERATOR-VALUE##</SW-COMPU-NUMERATOR>
    <SW-COMPU-DENOMINATOR>##SW-COMPU-RATIONAL-COEFFS-DENUMERATOR-VALUE##</SW-COMPU-DENOMINATOR>
  </SW-COMPU-RATIONAL-COEFFS>',

  'SW-INSTANCE' =>
  '<SW-INSTANCE ID="##SW-INSTANCE-ID##">
     <LONG-NAME>##SW-INSTANCE-LONG-NAME##</LONG-NAME>
     <SHORT-NAME>##SW-INSTANCE-SHORT-NAME##</SHORT-NAME>
     <CATEGORY>##SW-INSTANCE-CATEGORY##</CATEGORY>
     <SW-INSTANCE-PROPS-VARIANTS>
      <!--SW-INSTANCE-PROPS-VARIANT-->
     </SW-INSTANCE-PROPS-VARIANTS>
   </SW-INSTANCE>
   <!--SW-INSTANCE-->',

  'SW-INSTANCE-PROPS-VARIANT' =>
  '<SW-INSTANCE-PROPS-VARIANT>
     <SW-AXIS-CONTS>
       <SW-AXIS-CONT>
         <SW-AXIS-INDEX>##SW-INSTANCE-PROPS-VARIANT-AXIS-INDEX##</SW-AXIS-INDEX>
         <SW-VALUES-PHYS>##SW-INSTANCE-PROPS-VARIANT-VALUES-PHYS##</SW-VALUES-PHYS>
       </SW-AXIS-CONT>
     </SW-AXIS-CONTS>
   </SW-INSTANCE-PROPS-VARIANT>
   <!--SW-INSTANCE-PROPS-VARIANT-->'
};


####################################################################################################
# GetTemplate
####################################################################################################
sub GetTemplate
{
  return $Template;
}

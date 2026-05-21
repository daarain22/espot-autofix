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

package epmsrv_msr_gen;

#- pragmas and packages

use strict;
use Exporter;
use Data::Dumper;
use conf_process;
#use epm_msr_gen_template;


###################################################################################################
# Global variables
####################################################################################################
#Prefix for an MSR ID
my  $MSR_ID = 'ID';

#Global counter for creating IDs
my  $Counter = 0;

#String that contains the PaVaSt content
my  $pavast_cont;

#String that contains the PaCoIn content
my  $pacoin_cont;

#String that contains the PaVaCoIn content
my  $pavacoin_cont;

#String that contains the PaVaLa content
my  $pavala_cont;

#Hash that carries the MSR template
my  $msrTemplate;

#Hash with data type mapping
my  $datatype_map = {
                      'SINGLE'  =>  {
                        'uint8'   =>  'Val_Wu8',
                        'uint16'  =>  'Val_Wu16',
                        'uint32'  =>  'Val_Wu32',
                        'sint8'   =>  'Val_Ws8',
                        'sint16'  =>  'Val_Ws16',
                        'sint32'  =>  'Val_Ws32',
                                    },
                      'ARRAY'  =>  {
                        'uint8'   =>  'ValA_Wu8',
                        'uint16'  =>  'ValA_Wu16',
                        'uint32'  =>  'ValA_Wu32',
                        'sint8'   =>  'ValA_Ws8',
                        'sint16'  =>  'ValA_Ws16',
                        'sint32'  =>  'ValA_Ws32',
                                    },
                      'MESSAGE'  =>  {
                        'uint8'   =>  'uint8',
                        'uint16'  =>  'uint16',
                        'uint32'  =>  'uint32',
                        'sint8'   =>  'sint8',
                        'sint16'  =>  'sint16',
                        'sint32'  =>  'sint32',
                                    },
                    };
####################################################################################################
# List of allowed content for certain elements, together with the default value in case something
# invalid has been passed by the user
# VALUES lists all allowed values
# DEFAULT lists the default value to be used in case of invalidity
####################################################################################################
my  $allowedContents  =
{
  'SW-VARIABLE-USAGE' =>
  {
    'DEFAULT' =>  'READ',
    'VALUES'  =>  {
                    'READ'  =>  '',
                    'WRITE'  =>  '',
                    'READWRITE'  =>  '',
                  },
  },
};

#Hash with all elements that this generator provides as basics
my  $elements = {
    'FUNCTION'  =>  {
                      'SHORT-NAME'        => '',
                      'LONG-NAME'         => 'INSERT:SHORT-NAME',
                      'CATEGORY'          => 'PROCESS',
                      'RETURN-TYPE'       =>  'void',
                      'ARGUMENTS'         =>  [],
                      'USED-MESSAGES'     =>  [],
                      'USED-VALUES'       =>  [],
                    },
    'MESSAGE' =>  {
                    'SHORT-NAME'           => '',
                    'LONG-NAME'            => 'INSERT:SHORT-NAME',
                    'CATEGORY'             => 'VALUE',
                    'ADDR-METHOD'          => 'intRam',
                    'BASE-TYPE'           =>  '',
                    'CODE-SYNTAX'          => 'Msg_u16',
                    'COMPU-METHOD'         => 'OneToOne',
                    'IMPL-POLICY'          => 'MESSAGE',
                    'ACCESS-IMPL-POLICY'   => 'OPTIMIZED',
                },
    'VALUE' =>  {
                  'SHORT-NAME'          =>  '',
                  'LONG-NAME'           =>  'INSERT:SHORT-NAME',
                  'BASE-TYPE'           =>  'uint16',
                  'RECORD-LAYOUT'       =>  '',
                  'CODE-SYNTAX'         =>  '',
                  'CALIBRATION-ACCESS'  =>  'READ-ONLY',
                  'ADDR-METHOD'         =>  'dir',
                  'CONSTRAINTS'         =>  '',
                  'COMPU-METHOD'        =>  'OneToOne',
                  'INIT-VALUE'          =>  '25'
                },
    'VALUE-BLOCK' =>  {
                  'SHORT-NAME'          =>  '',
                  'LONG-NAME'           =>  'INSERT:SHORT-NAME',
                  'BASE-TYPE'           =>  'uint16',
                  'RECORD-LAYOUT'       =>  '',
                  'CODE-SYNTAX'         =>  '',
                  'CALIBRATION-ACCESS'  =>  'READ-ONLY',
                  'ADDR-METHOD'         =>  'dir',
                  'CONSTRAINTS'         =>  '',
                  'COMPU-METHOD'        =>  'OneToOne',
                  'INIT-VALUES'         =>  [25, 42]
                },
    'SYSTEM-CONST'  =>  {
                  'SHORT-NAME'          =>  '',
                  'LONG-NAME'           =>  'INSERT:SHORT-NAME',
                  'CATEGORY'            =>  'CODED',
                  'CALIBRATION-ACCESS'  =>  'READ-ONLY',
                  'BASE-TYPE'           =>  'uint16',
                  'COMPU-METHOD'        =>  'OneToOne',
                  'VALUE'               =>  '25'
                        },
    'COMPU-METHOD'=>  {
                  'SHORT-NAME'          =>  '',
                  'LONG-NAME'           =>  'INSERT:SHORT-NAME',
                  'CATEGORY'            =>  'RAT_FUNC',
                  'SW-UNIT-REF'         =>  '',
                  'DIRECTION'           =>  'PHYS-TO-INT',
                  'LOWER-LIMIT'         =>  '?',
                  'UPPER-LIMIT'         =>  '?',
                  'RATIONAL-COEFFS-NUM'   =>  '?',
                  'RATIONAL-COEFFS-DENUM' =>  '?',
                  'COMPU-CONST'         =>  '?',
                      },
    'TAB-VERB'  =>  {
                      'SHORT-NAME'          =>  '',
                      'LONG-NAME'           =>  'INSERT:SHORT-NAME',
                      'CATEGORY'            =>  'TAB_VERB',
                    },
    'DATA-CONSTRAINT'  =>  {
                  'SHORT-NAME'          =>  '',
                  'LONG-NAME'           =>  'INSERT:SHORT-NAME',
                  'CATEGORY'            =>  'CODED',
                  'LOWER-LIMIT'         =>  '25',
                  'UPPER-LIMIT'         =>  '0',
                            }
                };

#Hash with all MSW keywords in the template with it's replacement text and default-values
my  $PaVaStReplaces =
        {
          'SW-DATA-CONSTR' => {
                                'SW-DATA-CONSTR-ID'                 =>  '',
                                'SW-DATA-CONSTR-LONG-NAME'          =>  '',
                                'SW-DATA-CONSTR-SHORT-NAME'         =>  '',
                                'SW-DATA-CONSTR-SCALE-LOWER-LIMIT'  =>  '',
                                'SW-DATA-CONSTR-SCALE-UPPER-LIMIT'  =>  ''
                              },
          'SW-CALPRM' => {
                                 'CATEGORY'                         => '',
                                 'SW-CALPRM-COMPU-METHOD-REF'       => '',
                                 'SW-CALPRM-CODE-SYNTAX-REF'        => '',
                                 'SW-CALPRM-AXIS-TYPE-REF'          => '',
                                 'SW-CALPRM-AXIS-INDEX'             => '',
                                 'SW-CALPRM-NUMBER-OF-AXIS-POINTS'  => '',
                                 'SW-CALPRM-ID'                     => '',
                                 'SW-CALPRM-ADDR-METHOD-REF'        => '',
                                 'SW-CALPRM-BASE-TYPE-REF'          => '',
                                 'SW-CALPRM-RECORD-LAYOUT-REF'      => '',
                                 'SW-CALPRM-LONG-NAME'              => '',
                                 'SW-CALPRM-CALIBRATION-ACCESS'     => '',
                                 'SW-CALPRM-SHORT-NAME'             => ''
                         },
          'SW-INSTANCE-TREE' => {
                                  'SW-INSTANCE-TREE-CATEGORY'       => '',
                                  'SW-INSTANCE-TREE-LONG-NAME'      => '',
                                  'SW-INSTANCE-TREE-ID'             => ''
                                },
          'UPPER-LIMIT' => {
                             'UPPER-LIMIT-VALUE'                    => ''
                           },
          'SW-SYSTEMCONST' => {
                                'SW-SYSTEMCONST-COMPU-METHOD-REF'   => '',
                                'SW-SYSTEMCONST-CALIBRATION-ACCESS' => '',
                                'SW-SYSTEMCONST-VALUE-CODED'        => '',
                                'SW-SYSTEMCONST-SHORT-NAME'         => '',
                                'SW-SYSTEMCONST-BASE-TYPE-REF'      => '',
                                'SW-SYSTEMCONST-LONG-NAME'          => '',
                                'SW-SYSTEMCONST-ID'                 => ''
                              },
          'LOWER-LIMIT' => {
                             'LOWER-LIMIT-VALUE'                    => ''
                           },
          'SW-COMPU-CONST' => {
                                'SW-COMPU-CONST-VALUE'              => ''
                              },
          'SW-COMPU-RATIONAL-COEFFS' => {
                                'SW-COMPU-RATIONAL-COEFFS-NUMERATOR-VALUE'    => '',
                                'SW-COMPU-RATIONAL-COEFFS-DENUMERATOR-VALUE'  => ''
                                        },
          'MSRSW' => {
                       'MSRSW-SHORT-NAME'                           => '',
                       'MSRSW-CATEGORY'                             => '',
                       'SW-SYSTEM-ID'                               => '',
                       'SW-FEATURE-SHORT-NAME'                      => '',
                       'SW-FEATURE-UNIQUE-NAME'                     => '',
                       'DATE'                                       => '',
                       'SW-FEATURE-CATEGORY'                        => '',
                       'SW-FEATURE-ID'                              => '',
                       'SW-FEATURE-INTERFACE-ID'                    => '',
                       'SW-FEATURE-INTERFACE-LONG-NAME'             => '',
                       'SW-FEATURE-INTERFACE-SHORT-NAME-EX'         => '',
                       'SW-FEATURE-INTERFACE-SHORT-NAME-IM'         => '',
                       'SW-INSTANCE-TREE-ID'                        => '',

                     },
          'SW-COMPU-METHOD' => {
                                 'SW-COMPU-METHOD-SHORT-NAME'       => '',
                                 'SW-COMPU-METHOD-LONG-NAME'        => '',
                                 'SW-COMPU-METHOD-ID'               => '',
                                 'SW-COMPU-METHOD-CATEGORY'         => '',
                                 'SW-COMPU-METHOD-UNIT-REF'         => ''
                               },
          'SW-INSTANCE' => {
                             'SW-INSTANCE-CATEGORY'                 => '',
                             'SW-INSTANCE-SHORT-NAME'               => '',
                             'SW-INSTANCE-ID'                       => '',
                             'SW-INSTANCE-LONG-NAME'                => ''
                           },
          'SW-CALPRM-REF' => {
                               'SW-CALPRM-REF-CALPRM-REF'           => '',
                             },

          'SW-COMPU-METHOD-REF' => {
                                      'SW-COMPU-METHOD-REF' => '',
                                    },

          'SW-DATA-CONSTR-REF' => {
                                    'SW-DATA-CONSTR-REF' => '',
                                  },
          'SW-SERVICE-REF' => {
                                'SW-SERVICE-REF' => '',
                              },
          'SW-SYSTEMCONST-REF' => {
                                'SW-SYSTEMCONST-REF' => '',
                                    },
          'SW-VARIABLE-REF' => {
                                  'SW-VARIABLE-REF' => '',
                                },

          'SW-INSTANCE-PROPS-VARIANT' => {
                                           'SW-INSTANCE-PROPS-VARIANT-VALUES-PHYS'  => '',
                                           'SW-INSTANCE-PROPS-VARIANT-AXIS-INDEX'   => ''
                                         },
          'SW-FEATURE-INTERFACE' => {
                                      'SW-FEATURE-INTERFACE-SHORT-NAME-EX'  => '',
                                      'SW-FEATURE-INTERFACE-SHORT-NAME-IM'  => '',
                                      'SW-FEATURE-INTERFACE-LONG-NAME'      => '',
                                      'SW-FEATURE-INTERFACE-ID'             => ''
                                    },
          'SW-VALUES-CODED' =>  {'SW-SYSTEMCONST-VALUE-CODED' => ''},
          'SW-VALUES-PHYS'  =>  {'SW-SYSTEMCONST-VALUE-PHYS' => ''},
          'SW-VARIABLE'     =>  {
                                  'SW-VARIABLE-ID'                   => '',
                                  'SW-VARIABLE-LONG-NAME'            => '',
                                  'SW-VARIABLE-SHORT-NAME'           => '',
                                  'SW-VARIABLE-CATEGORY'             => '',
                                  'SW-VARIABLE-ADDR-METHOD'          => '',
                                  'SW-VARIABLE-BASE-TYPE-REF'        => '',
                                  'SW-VARIABLE-CODE-SYNTAX-REF'      => '',
                                  'SW-VARIABLE-COMPU-METHOD-REF'     => '',
                                  'SW-VARIABLE-IMPL-POLICY'          => '',
                                  'SW-VARIABLE-ACCESS-IMPL-POLICY'   => '',
                                },
          'SW-VARIABLE-REF' => {
                               'SW-VARIABLE-REF-VARIABLE-REF'           => '',
                             },
          'SW-SERVICE'      =>  {
                                  'SW-SERVICE-LONG-NAME'    =>  '',
                                  'SW-SERVICE-SHORT-NAME'   =>  '',
                                  'SW-SERVICE-CATEGORY'     =>  '',
                                },
          'SW-SERVICE-ARG'  =>  {
                                  'SW-DATA-DEF-PROP'            =>  '',
                                },
          'SW-POINTER'        =>  {},
          'SW-BASE-TYPE-REF'  =>  {
                                    'SW-BASE-TYPE-REF'  =>  '',
                                  },
          'SW-ACCESSED-VARIABLE'  =>  {
                                        'SW-VARIABLE-REF'         =>  '',
                                        'SW-VARIABLE-USAGE'       =>  '',
                                        'SW-VARIABLE-ACCESS-IMPL' =>  '',
                                      },
          'SW-SERVICE-RETURN'     =>  {
                                        'SW-SERVICE-RETURN-SW-BASE-TYPE-REF'  =>  '',
                                      },

          'SW-SERVICE-ARG-SW-ARRAYSIZE' =>  {
                                              'SW-SERVICE-ARG-SW-ARRAYSIZE' =>  '',
                                            },
          'SW-SERVICE-REF'              =>  {'SW-SERVICE-REF' => ''},
          'SW-FEATURE-IMPORT-VARIABLE-REF'  =>  {'SW-FEATURE-IMPORT-VARIABLE-REF' => ''},
          'SW-FEATURE-IMPORT-CALPRM-REF'  =>  {'SW-FEATURE-IMPORT-CALPRM-REF' => ''},

        };

# String containing pavala raw format
($pavala_cont = <<"CONTENT");
<?xml version="1.0" encoding="ISO-8859-1"?>
<!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN" "msrsw_v222_rb17.xml.dtd">
<MSRSW>
  <CATEGORY>PaVaLa</CATEGORY>
  <ADMIN-DATA>
     <COMPANY-DOC-INFOS>
        <COMPANY-DOC-INFO>
          <COMPANY-REF>RB</COMPANY-REF>
          <SDGS>
             <SDG GID="RBHead-NESTOR-Keywords">
                <SD GID="Filename"></SD>
                <SD GID="Author"></SD>
                <SD GID="Function"></SD>
                <SD GID="Domain"></SD>
                <SD GID="User"></SD>
                <SD GID="Date"></SD>
                <SD GID="Class"></SD>
                <SD GID="Name"></SD>
                <SD GID="Variant"></SD>
                <SD GID="Revision"></SD>
                <SD GID="Type"></SD>
                <SD GID="State"></SD>
                <SD GID="FDEF"></SD>
                <SD GID="History"></SD>
             </SDG>
          </SDGS>
        </COMPANY-DOC-INFO>
     </COMPANY-DOC-INFOS>
  </ADMIN-DATA>
  <SW-SYSTEMS>
     <SW-SYSTEM><LONG-NAME>EDC/ME(D) 17</LONG-NAME><SHORT-NAME>MEDC17</SHORT-NAME>
        <SW-DATA-DICTIONARY-SPEC>
          <SW-VARIABLES>
</PAVALA_STRING/>          </SW-VARIABLES>
        </SW-DATA-DICTIONARY-SPEC>
     </SW-SYSTEM>
  </SW-SYSTEMS>
</MSRSW>

CONTENT

# Temporary arrays containing pavala data for different languages
my @pavalaData_en_a;
my @pavalaData_de_a;
my @pavalaData_fr_a;
my @pavalaData_it_a;


####################################################################################################
# Initialization of this generator.
#
# \param   sw_feature_long_name             Long name of sw feature
# \param   sw_feature_category              Category name of sw feature
# \param   sw_feature_interface_short_name  Short name of sw feature interface
# \return  none
# \retval  none
####################################################################################################
sub New
{
  my $invocant = shift;
  my $class    = ref($invocant) || $invocant;
  my $self_h   = {
                     sw_feature_long_name            => "",         # Long name
                     sw_feature_category             => undef,      # 'STC' or 'FCT'
                     sw_feature_interface_short_name => undef,      # Interface short name
                     id                              => $MSR_ID,    # Prefix for an MSR ID
                     conf_msr_gen_interface_version  => undef,      # conf_msr_gen interface version
                     @_,
                 };
  # Initialisation of required arguments
  my $xSW_FEATURE_LN                  = $self_h->{sw_feature_long_name};
  my $xSW_FEATURE_CAT                 = $self_h->{sw_feature_category};
  my $xSW_FEATURE_INT_SN              = $self_h->{sw_feature_interface_short_name};
  my $xSW_FEATURE_SN                  = "";
  my $xCONF_MSR_GEN_INTERFACE_VERSION = $self_h->{conf_msr_gen_interface_version};

  # Evaluating interface version
  if(conf_process::GetInterfaceVersion() eq "1")
  {
      # Case 1: assume conf_process does not support pavastvariant filelists, means
      # conf_process::GetInterfaceVersion() is equal to "1", then _auto is added to short name
      $xSW_FEATURE_SN     = $xSW_FEATURE_INT_SN . "_auto";
  }
  else
  {
      # Evaluate package interface version
      if(defined $xCONF_MSR_GEN_INTERFACE_VERSION)
      {
          # Case 2: assume conf_process supports pavastvariant filelists, means
          # conf_process::GetInterfaceVersion() is not equal to "1", then auto is not added to short
          # name if package version is new and does not create _auto files
          $xSW_FEATURE_SN     = "$xSW_FEATURE_INT_SN";
      }
      else
      {
          # Case 3: assume conf_process supports pavastvariant filelists, means
          # conf_process::GetInterfaceVersion() is not equal to "1", then _auto is normally not
          # added to short name, but if package version is old, then it still creates _auto files.
          # Therefore conf_msr_gen has to add _auto to short name to be compatible.
          $xSW_FEATURE_SN     = $xSW_FEATURE_INT_SN . "_auto";
      }
  }

@pavalaData_en_a = ();
@pavalaData_de_a = ();
@pavalaData_fr_a = ();
@pavalaData_it_a = ();



  #Get the new ID tag
  $MSR_ID = $self_h->{id};

  # Conflict Management
  SWITCH:
  {
      if(!defined $xSW_FEATURE_CAT
         ||
         ($xSW_FEATURE_CAT ne "FCT" && $xSW_FEATURE_CAT ne "STC"))    { Exit("From New routine, FeatCat is: " . $xSW_FEATURE_CAT . Dumper(caller)); last SWITCH; }
      if(!defined $xSW_FEATURE_INT_SN)                                { Exit("From New routine, xSW_FEATURE_SN missing" . Dumper(caller)); last SWITCH; }
  }

  #Open the template file
  $msrTemplate = epm_msr_gen_template::GetTemplate();

  #Create PaVast and PaCoIn basic structure
  $pavast_cont = Create_MSR_Element('MSRSW', {
          'MSRSW-SHORT-NAME'                   => $xSW_FEATURE_LN,
          'MSRSW-CATEGORY'                     => 'PaVaSt',
          'SW-SYSTEM-ID'                       => CreateID($xSW_FEATURE_LN),
          'SW-FEATURE-SHORT-NAME'              => $xSW_FEATURE_SN,
          'SW-FEATURE-UNIQUE-NAME'             => $xSW_FEATURE_SN,
          'DATE'                               => GetDate(1),
          'SW-FEATURE-ID'                      => CreateID("SW_FEATURE_" . $xSW_FEATURE_SN),
          'SW-FEATURE-CATEGORY'                =>  $xSW_FEATURE_CAT,
          'SW-FEATURE-INTERFACE-ID'            => CreateID("SW_FEATURE_INTERFACE_" . $xSW_FEATURE_INT_SN),
          'SW-FEATURE-INTERFACE-LONG-NAME'     => $xSW_FEATURE_INT_SN,
          'SW-FEATURE-INTERFACE-SHORT-NAME-EX' => $xSW_FEATURE_INT_SN . "_Ex",
          'SW-FEATURE-INTERFACE-SHORT-NAME-IM' => $xSW_FEATURE_INT_SN . "_Im",
          'SW-INSTANCE-TREE-ID'                => CreateID('INST_TREE_' . $xSW_FEATURE_INT_SN)
                                            });

  $pacoin_cont = Create_MSR_Element('MSRSW',  {
          'MSRSW-SHORT-NAME'                   => $xSW_FEATURE_LN,
          'MSRSW-CATEGORY'                     => 'PaCoIn',
          'SW-SYSTEM-ID'                       => CreateID($xSW_FEATURE_LN),
          'SW-FEATURE-SHORT-NAME'              => $xSW_FEATURE_SN,
          'SW-FEATURE-UNIQUE-NAME'             => $xSW_FEATURE_SN,
          'DATE'                               => GetDate(1),
          'SW-FEATURE-ID'                      => CreateID("SW_FEATURE_" . $xSW_FEATURE_SN),
          'SW-FEATURE-CATEGORY'                =>  $xSW_FEATURE_CAT,
          'SW-FEATURE-INTERFACE-ID'            => CreateID("SW_FEATURE_INTERFACE_" . $xSW_FEATURE_INT_SN),
          'SW-FEATURE-INTERFACE-LONG-NAME'     => $xSW_FEATURE_INT_SN,
          'SW-FEATURE-INTERFACE-SHORT-NAME-EX' => $xSW_FEATURE_INT_SN . "_Ex",
          'SW-FEATURE-INTERFACE-SHORT-NAME-IM' => $xSW_FEATURE_INT_SN . "_Im",
          'SW-INSTANCE-TREE-ID'                => CreateID('INST_TREE_' . $xSW_FEATURE_INT_SN)
                                            });

  $pavacoin_cont = Create_MSR_Element('MSRSW', {
          'MSRSW-SHORT-NAME'                   => $xSW_FEATURE_LN,
          'MSRSW-CATEGORY'                     => 'PaVaSt',
          'SW-SYSTEM-ID'                       => CreateID($xSW_FEATURE_LN),
          'SW-FEATURE-SHORT-NAME'              => $xSW_FEATURE_SN,
          'SW-FEATURE-UNIQUE-NAME'             => $xSW_FEATURE_SN,
          'DATE'                               => GetDate(1),
          'SW-FEATURE-ID'                      => CreateID("SW_FEATURE_" . $xSW_FEATURE_SN),
          'SW-FEATURE-CATEGORY'                =>  $xSW_FEATURE_CAT,
          'SW-FEATURE-INTERFACE-ID'            => CreateID("SW_FEATURE_INTERFACE_" . $xSW_FEATURE_INT_SN),
          'SW-FEATURE-INTERFACE-LONG-NAME'     => $xSW_FEATURE_INT_SN,
          'SW-FEATURE-INTERFACE-SHORT-NAME-EX' => $xSW_FEATURE_INT_SN . "_Ex",
          'SW-FEATURE-INTERFACE-SHORT-NAME-IM' => $xSW_FEATURE_INT_SN . "_Im",
          'SW-INSTANCE-TREE-ID'                => CreateID('INST_TREE_' . $xSW_FEATURE_INT_SN)
                                            });
  #Reset counter
  $Counter = 0;

  return bless $self_h, $class;
}


####################################################################################################
# Exit routine
#
# \param   none
# \return  none
# \retval  none
####################################################################################################
sub Exit
{
  print "ERROR (msrsw_generator)\n";
  print "Required arguments not available!\n";
  print "Error message: " . $_[0] . "\n";
}


####################################################################################################
# AddElements
#   This is a wrapper function for AddElement. You can add as much elements as you want with this
#   function
# parameters: 0: Pointer to array with all elements
# Return value:
#   Returns an empty string if all operations where successfull or an error string in case not.
####################################################################################################
sub AddElements
{
  my  ($self, $params)  = @_;
  my  $param;
  my  $success;
  my  $retval = "";

  foreach $param (@{$params})
  {
    #Call AddElement for each element that is in the array
    $success = AddElement($self, \%{$param});
    if($success == 0)
    {
      #Adding the element wasn't successfull.
      $retval .=  "MSR_GENERATOR ERROR: Adding the element " . $param->{'SHORT-NAME'} . " of type ".
                  $param->{'TYPE'} . " wasn't successfull\n";
    }
  }
  return $retval;
}


####################################################################################################
# AddElement
#   Adds an element to either the PaVaSt or the PaCoIn string. (Depending where the information of
#   the element belongs to)
# parameters: 0: Pointer to parameter hash
# Return value:
#   Returns "1" if the "add" process did succeed, "0" if not
####################################################################################################
sub AddElement
{
  my  ($self, $params)  = @_;
  if($params->{TYPE} eq 'TAB-VERB')
  {
    $self->AddTabVerb($params);
    return 1;
  }
  if($params->{TYPE} eq 'MESSAGE')
  {
    $self->AddMessage($params);
    return 1;
  }
  if($params->{TYPE} eq 'FUNCTION')
  {
    $self->AddFunction($params);
    return 1;
  }
  if($params->{TYPE} eq 'VALUE')
  {
    $self->AddValue($params);
    return 1;
  }
  if($params->{TYPE} eq 'VALUE-BLOCK')
  {
    $self->AddValueBlock($params);
    return 1;
  }
  if($params->{TYPE} eq 'COMPU-METHOD')
  {
    $self->AddCompuMethod($params);
    return 1;
  }
  if($params->{TYPE} eq 'SYSTEM-CONST')
  {
    $self->AddSystemConst($params);
    return 1;
  }
  if($params->{TYPE} eq 'DATA-CONSTRAINT')
  {
    $self->AddDataConstraints($params);
    return 1;
  }
  print STDOUT  "Type of element not known!!\n";
  return 0;
}

####################################################################################################
# CheckParams
#   Counterchecks the given parameter with the template values.
#   Values that are in the template but not given as parameter, are filled with the default value.
####################################################################################################
sub CheckParams
{
  my  ($type, $params)  = @_;
  my  $key;

  foreach $key (keys %{$elements->{$type}})
  {
    if(!defined($$params->{$key}) or $$params->{$key} eq "")
    {
      #Parameter hash doesn't carry the key or it's empty -> therefore copy it from the default hash
      if($elements->{$type}->{$key} eq "")
      {
      }
      else
      {
        if($elements->{$type}->{$key} =~ /INSERT:/)
        {
          #Default value of this key is taken from another key
          $$params->{$key} = $$params->{$'};
        }
        else
        {
          if($elements->{$type}->{$key} eq "?")
          {
            #Value is absolutely optional - assign empty value
            $$params->{$key} = "";
          }
          else
          {
            #Take default value from template
            $$params->{$key} = $elements->{$type}->{$key};
          }
        }
      }
    }
  }
}


####################################################################################################
# AddValue
#   Adds a value, i.e. a SW-CALPRM to the PaVast and the init values to the PaCoIn
# parameters: 0: Pointer to hash with values
####################################################################################################
sub AddValue
{
  my  ($self, $params) = @_;
  my  $calPrmTxt;
  my  $calPrmRefTxt;
  my  $calPrmParam  = ();
  my  $swInstance;
  my  $swInstPropVar;

  #Check parameter values and replace non-existing with default values...
  CheckParams("VALUE", \$params);

  #Create PaCoIn content
  $swInstance = Create_MSR_Element('SW-INSTANCE', {
                     'SW-INSTANCE-CATEGORY'             => 'VALUE',
                     'SW-INSTANCE-SHORT-NAME'           => $params->{"SHORT-NAME"},
                     'SW-INSTANCE-ID'                   => CreateID('SW_INSTANCE' . $params->{"LONG-NAME"}),
                     'SW-INSTANCE-LONG-NAME'            => $params->{"LONG-NAME"}
                                                      });
  $swInstPropVar = Create_MSR_Element('SW-INSTANCE-PROPS-VARIANT',  {
               'SW-INSTANCE-PROPS-VARIANT-VALUES-PHYS'  => "<V>" . $params->{"INIT-VALUE"} . "</V>",
               'SW-INSTANCE-PROPS-VARIANT-AXIS-INDEX'   => '0'
                                                                    });
  #Insert all elements into the root element
  InsertElement('SW-INSTANCE-PROPS-VARIANT',  $swInstPropVar,   \$swInstance);
  InsertElement('SW-INSTANCE',                $swInstance,      \$pacoin_cont);

  #Add the SW-INSTANCE into PaVaCoIn, also
  InsertElement('SW-INSTANCE',                $swInstance,      \$pavacoin_cont);

  #Create parameter hash for CALPRM
  $calPrmParam =
  {
   'CATEGORY'                         => 'VALUE',
   'SW-CALPRM-COMPU-METHOD-REF'       => $params->{"COMPU-METHOD"},
   'SW-CALPRM-CODE-SYNTAX-REF'        => $datatype_map->{"SINGLE"}->{$params->{"BASE-TYPE"}},
   'SW-CALPRM-AXIS-TYPE-REF'          => '',
   'SW-CALPRM-AXIS-INDEX'             => '',
   'SW-CALPRM-NUMBER-OF-AXIS-POINTS'  => '',
   'SW-CALPRM-ID'                     => CreateID($params->{"SHORT-NAME"}),
   'SW-CALPRM-ADDR-METHOD-REF'        => $params->{"ADDR-METHOD"},
   'SW-CALPRM-BASE-TYPE-REF'          => $params->{"BASE-TYPE"},
   'SW-CALPRM-RECORD-LAYOUT-REF'      => $datatype_map->{SINGLE}->{$params->{"BASE-TYPE"}},
   'SW-CALPRM-LONG-NAME'              => $params->{"LONG-NAME"},
   'SW-CALPRM-CALIBRATION-ACCESS'     => $params->{"CALIBRATION-ACCESS"},
   'SW-CALPRM-SHORT-NAME'             => $params->{"SHORT-NAME"}
  };
  #Create a calibration parameter
  $calPrmTxt    = Create_MSR_Element("SW-CALPRM", $calPrmParam);
  #Create a reference to this calibration parameter
  $calPrmRefTxt = Create_MSR_Element("OWNED-SW-CALPRM-REF",
                                            {
                                              'SW-CALPRM-REF-CALPRM-REF' => $params->{"SHORT-NAME"}
                                            });
  #Insert calibration parameter into PaVaSt
  InsertElement("SW-CALPRM", $calPrmTxt, \$pavast_cont);
  #Insert reference to calibration parameter into PaVaSt
  InsertElement("OWNED-SW-CALPRM-REF", $calPrmRefTxt, \$pavast_cont);
  #Insert calibration parameter into PaVaCoIn
  InsertElement("SW-CALPRM", $calPrmTxt, \$pavacoin_cont);
  #Insert reference to calibration parameter into PaVaCoIn
  InsertElement("OWNED-SW-CALPRM-REF", $calPrmRefTxt, \$pavacoin_cont);
}


sub ParseArgName
{
  my  ($arg)  = @_;
  my  $retHash  = {
                    argument  =>  $arg,
                    pointer   =>  0,
                    type      =>  undef,
                    array     =>  0,
                    arraysize =>  -1,
                  };
  if($arg =~ /^(\*)/)
  {
    $retHash->{pointer} = 1;
    $arg =~ s/^\*//;
  }
  if($arg =~ /(.*)\[([0-9]+)/)
  {
    $retHash->{array}     = 1;
    $retHash->{arraysize} = $2;
    $arg =~ s/\[.*\]//;
  }
  $retHash->{type} =  $arg;
  return $retHash;
}

####################################################################################################
# AddFunction
#   Adds a function, i.e. SW-SERVICE
# $_[0] Pointer to hash with values
####################################################################################################
sub AddFunction
{
  my  ($self, $params) = @_;

  #Check parameter values and replace non-existing with default values...
  CheckParams("FUNCTION", \$params);

  #Create reference to SW-SERVICE
  my  $swServiceRef = Create_MSR_Element("SW-SERVICE-REF", {'SW-SERVICE-REF' => $params->{'SHORT-NAME'}});
  #Create parameter hash for SW-SERVICE
  my  $swService =  Create_MSR_Element(
  "SW-SERVICE",
  {
    'SW-SERVICE-LONG-NAME'    =>  $params->{'LONG-NAME'},
    'SW-SERVICE-SHORT-NAME'   =>  $params->{'SHORT-NAME'},
    'SW-SERVICE-CATEGORY'     =>  $params->{CATEGORY},
  });
  #Create the return type
  my  $return = Create_MSR_Element
  (
    "SW-SERVICE-RETURN",
    {
      'SW-SERVICE-RETURN-SW-BASE-TYPE-REF'  =>  $params->{'RETURN-TYPE'}
    }
  );
  #Create the arguments
  foreach my $argName (@{$params->{ARGUMENTS}})
  {
    my  $parseArg = ParseArgName($argName);
    my  $arg =  Create_MSR_Element("SW-SERVICE-ARG",{});
    if($parseArg->{pointer})
    {
      #Pointer
      #Ceate SW-POINTER
      my  $ptr = Create_MSR_Element("SW-POINTER",{});
      #Create BASE-TYPE-REF
      my  $btr  = Create_MSR_Element("SW-BASE-TYPE-REF", {"SW-BASE-TYPE-REF" => $parseArg->{type}});
      #ADD BASE-TYPE-REF to SW-POINTER
      $ptr =~ s/<!--SW-BASE-TYPE-REF-->/$btr/;
      #Put DATA-DEF-PROP into SW-SERVICE-ARG
      $arg =~ s/<!--SW-POINTER-->/$ptr/;
    }
    else
    {
      #Normal variable
      #Create BASE-TYPE-REF
      my  $btr  = Create_MSR_Element("SW-BASE-TYPE-REF", {"SW-BASE-TYPE-REF" => $parseArg->{type}});
      #ADD BASE-TYPE-REF to SW-ARG
      $arg =~ s/<!--SW-BASE-TYPE-REF-->/$btr/;
    }
    if($parseArg->{array})
    {
      #Array, add the array size to the argument
      my $arSize =  Create_MSR_Element
                    (
                      "SW-ARRAYSIZE",
                      {
                        'SW-SERVICE-ARG-SW-ARRAYSIZE' =>  $parseArg->{arraysize},
                      }
                    );
      $arg =~ s/<!--SW-ARRAY-SIZE-->/$arSize/;
    }
    #Put argument into SW-SERVICE
    $swService =~ s/<!--SW-SERVICE-ARG-->/$arg/;
  }
  #Create the used messages
  foreach my $usedMess (@{$params->{'USED-MESSAGES'}})
  {
    my $usage = $usedMess->{'USAGE'};
    if(!defined($allowedContents->{'SW-VARIABLE-USAGE'}{VALUES}{$usage}))
    {
      $usage = $allowedContents->{'SW-VARIABLE-USAGE'}{DEFAULT};
    }
    my  $accVar = Create_MSR_Element
                  (
                    "SW-ACCESSED-VARIABLE",
                    {
                      'SW-VARIABLE-REF'         =>  $usedMess->{'SHORT-NAME'},
                      'SW-VARIABLE-USAGE'       =>  $usage,
                      'SW-VARIABLE-ACCESS-IMPL' =>  'OPTIMIZED',
                    }
                  );
    $swService =~ s/<!--SW-ACCESSED-VARIABLE-->/$accVar/;

    #Add the message in the import interface...
    my  $swVariableRef= Create_MSR_Element
                        ("SW-FEATURE-IMPORT-VARIABLE-REF",
                          {
                            'SW-FEATURE-IMPORT-VARIABLE-REF' => $usedMess->{"SHORT-NAME"}
                          }
                        );
    InsertElement("SW-FEATURE-IMPORT-VARIABLE-REF", $swVariableRef, \$pavast_cont);
    InsertElement("SW-FEATURE-IMPORT-VARIABLE-REF", $swVariableRef, \$pavacoin_cont);
  }
  #Create the used cal-params (or values sa we call them...)
  foreach my $usedValue (@{$params->{'USED-VALUES'}})
  {
    my  $cpr  = Create_MSR_Element("SW-CALPRM-REF", {'SW-CALPRM-REF-CALPRM-REF' => $usedValue});
    $swService =~ s/<!--SW-CALPRM-REF-->/$cpr/;
    #Add the calparam in the import interface...
    my  $swCalParamRef= Create_MSR_Element
                        ("SW-FEATURE-IMPORT-CALPRM-REF",
                          {
                            'SW-FEATURE-IMPORT-CALPRM-REF' => $usedValue
                          }
                        );
    InsertElement("SW-FEATURE-IMPORT-CALPRM-REF", $swCalParamRef, \$pavast_cont);
    InsertElement("SW-FEATURE-IMPORT-CALPRM-REF", $swCalParamRef, \$pavacoin_cont);
  }
  $swService =~ s/<!--SW-SERVICE-RETURN-->/$return/;


#hmn2fe: OWNED prüfen!
  #Insert SW-SERVICE into PaVaSt
  InsertElement("SW-SERVICE", $swService, \$pavast_cont);
  #Insert reference to SW-SERVICE into PaVaSt
  InsertElement("OWNED-SW-SERVICE-REF", $swServiceRef, \$pavast_cont);
  #Insert SW-SERVICE into PaVaSt
  InsertElement("SW-SERVICE", $swService, \$pavacoin_cont);
  #Insert reference to SW-SERVICE into PaVaSt
  InsertElement("SW-SERVICE-REF", $swServiceRef, \$pavacoin_cont);
}

####################################################################################################
# AddMessage
#   Adds a message, i.e. SW-VARIABLE with IMPL-POLICY == Message
# $_[0] Pointer to hash with values
####################################################################################################
sub AddMessage
{
  my  ($self, $params) = @_;
  my  $swVariableCnt= {};
  my  $swVariable   = "";
  my  $swVariableRef= "";

  #Check parameter values and replace non-existing with default values...
  CheckParams("MESSAGE", \$params);

  #Create parameter hash for MESSAGE
  $swVariableCnt =
  {
    'SW-VARIABLE-ID'                   => CreateID($params->{"SHORT-NAME"}),
    'SW-VARIABLE-LONG-NAME'            => $params->{"LONG-NAME"},
    'SW-VARIABLE-SHORT-NAME'           => $params->{"SHORT-NAME"},
    'SW-VARIABLE-CATEGORY'             => 'VALUE',
    'SW-VARIABLE-ADDR-METHOD'          => $params->{"ADDR-METHOD"},
    'SW-VARIABLE-BASE-TYPE-REF'        => $datatype_map->{"MESSAGE"}->{$params->{"BASE-TYPE"}},
    'SW-VARIABLE-CODE-SYNTAX-REF'      => 'Msg_u16',
    'SW-VARIABLE-COMPU-METHOD-REF'     => $params->{"COMPU-METHOD"},
    'SW-VARIABLE-IMPL-POLICY'          => 'MESSAGE',
    'SW-VARIABLE-ACCESS-IMPL-POLICY'   => 'OPTIMIZED',
  };

  $swVariable   = Create_MSR_Element("SW-VARIABLE", $swVariableCnt);
  $swVariableRef= Create_MSR_Element
                  ("SW-VARIABLE-REF",
                    {
                      'SW-VARIABLE-REF-VARIABLE-REF' => $params->{"SHORT-NAME"}
                    }
                  );

  #Insert calibration parameter into PaVaSt
  InsertElement("SW-VARIABLE", $swVariable, \$pavast_cont);
  #Insert reference to calibration parameter into PaVaSt
  InsertElement("SW-VARIABLE-REF", $swVariableRef, \$pavast_cont);

  #Insert calibration parameter into PaVaSt
  InsertElement("SW-VARIABLE", $swVariable, \$pavacoin_cont);
  #Insert reference to calibration parameter into PaVaSt
  InsertElement("OWNED-SW-VARIABLE-REF", $swVariableRef, \$pavacoin_cont);

}


####################################################################################################
# AddValueBlock
#   Adds a value block, i.e. a SW-CALPRM to the PaVast and the init values to the PaCoIn
# parameters: 0: Pointer to hash with values
####################################################################################################
sub AddValueBlock
{
  my  ($self, $params) = @_;
  my  $calPrmTxt;
  my  $calPrmRefTxt;
  my  $calPrmParam    = ();
  my  $swInstance;
  my  $swInstPropVar;
  my  $value;
  my  $initValues = "";

  #Check parameter values and replace non-existing with default values...
  CheckParams("VALUE", \$params);

  #Create PaCoIn content
  $swInstance = Create_MSR_Element('SW-INSTANCE', {
                     'SW-INSTANCE-CATEGORY'             => 'VALUE',
                     'SW-INSTANCE-SHORT-NAME'           => $params->{"SHORT-NAME"},
                     'SW-INSTANCE-ID'                   => CreateID('SW_INSTANCE' . $params->{"LONG-NAME"}),
                     'SW-INSTANCE-LONG-NAME'            => $params->{"LONG-NAME"}
                                                       });

 foreach $value (@{$params->{"INIT-VALUES"}})
  {
   $initValues .= "<V>" . $value . "</V>\n";
  }

  $swInstPropVar = Create_MSR_Element('SW-INSTANCE-PROPS-VARIANT',  {
                     'SW-INSTANCE-PROPS-VARIANT-VALUES-PHYS'  => $initValues,
                     'SW-INSTANCE-PROPS-VARIANT-AXIS-INDEX'   => '0'
                                                                    });
  #Insert all elements into the root element
  InsertElement('SW-INSTANCE-PROPS-VARIANT',  $swInstPropVar,   \$swInstance);
  InsertElement('SW-INSTANCE',                $swInstance,      \$pacoin_cont);

  #Add the SW-INSTANCE into PaVaCoIn, also
  InsertElement('SW-INSTANCE',                $swInstance,      \$pavacoin_cont);

  #Create parameter hash for CALPRM
  $calPrmParam =
  {
   'CATEGORY'                         => 'VALUE',
   'SW-CALPRM-COMPU-METHOD-REF'       => $params->{"COMPU-METHOD"},
   'SW-CALPRM-CODE-SYNTAX-REF'        => $datatype_map->{"SINGLE"}->{$params->{"BASE-TYPE"}},
   'SW-CALPRM-AXIS-TYPE-REF'          => '',
   'SW-CALPRM-AXIS-INDEX'             => '',
   'SW-CALPRM-NUMBER-OF-AXIS-POINTS'  => '',
   'SW-CALPRM-ID'                     => CreateID($params->{"SHORT-NAME"}),
   'SW-CALPRM-ADDR-METHOD-REF'        => $params->{"ADDR-METHOD"},
   'SW-CALPRM-BASE-TYPE-REF'          => $params->{"BASE-TYPE"},
   'SW-CALPRM-RECORD-LAYOUT-REF'      => $datatype_map->{SINGLE}->{$params->{"BASE-TYPE"}},
   'SW-CALPRM-LONG-NAME'              => $params->{"LONG-NAME"},
   'SW-CALPRM-CALIBRATION-ACCESS'     => $params->{"CALIBRATION-ACCESS"},
   'SW-CALPRM-SHORT-NAME'             => $params->{"SHORT-NAME"}
  };
  #Create a calibration parameter
  $calPrmTxt    = Create_MSR_Element("SW-CALPRM", $calPrmParam);
  #Create a reference to this calibration parameter
  $calPrmRefTxt = Create_MSR_Element("OWNED-SW-CALPRM-REF",
                                            {
                                              'SW-CALPRM-REF-CALPRM-REF' => $params->{"SHORT-NAME"}
                                            });
  #Insert calibration parameter into PaVaSt
  InsertElement("SW-CALPRM", $calPrmTxt, \$pavast_cont);
  #Insert reference to calibration parameter into PaVaSt
  InsertElement("OWNED-SW-CALPRM-REF", $calPrmRefTxt, \$pavast_cont);
  #Insert calibration parameter into PaVaCoIn
  InsertElement("SW-CALPRM", $calPrmTxt, \$pavacoin_cont);
  #Insert reference to calibration parameter into PaVaCoIn
  InsertElement("OWNED-SW-CALPRM-REF", $calPrmRefTxt, \$pavacoin_cont);
}


####################################################################################################
# AddCompuMethod
#   Adds a COMPU-METHOD to the PaVast
# parameters: 0: Pointer to hash with values
####################################################################################################
sub AddCompuMethod
{
  my  ($self, $params) = @_;
  my  $compuMethod ;
  my  $category;
  my  $content;
  my  $compuScale;
  my  $lowerLimit;
  my  $upperLimit;
  my  $compuConst;
  my  $ratCoeff;
  my  $numValues    = "";
  my  $denumValues  = "";
  my  @array;

  #Check parameter values and replace non-existing with default values...
  CheckParams("COMPU-METHOD", \$params);

  $compuScale = Create_MSR_Element('SW-COMPU-SCALE', {});
  if($params->{"LOWER-LIMIT"} ne "" and $params->{"LOWER-LIMIT"} ne "")
  {
    #COMPU-METHOD is of type
    $lowerLimit = Create_MSR_Element("LOWER-LIMIT", {
                                                    'LOWER-LIMIT-VALUE' => $params->{"LOWER-LIMIT"}
                                                    });
    $upperLimit = Create_MSR_Element("UPPER-LIMIT", {
                                                    'UPPER-LIMIT-VALUE' => $params->{"UPPER-LIMIT"}
                                                    });
    InsertElement("UPPER-LIMIT", $upperLimit, \$compuScale);
    InsertElement("LOWER-LIMIT", $lowerLimit, \$compuScale);
  }
  if($params->{"RATIONAL-COEFFS-NUM"} ne ""  and $params->{"RATIONAL-COEFFS-DENUM"} ne "")
  {
    foreach  (@{$params->{"RATIONAL-COEFFS-NUM"}})
    {
      $numValues .= "<V>" . $_ . "</V>\n";
    }
    foreach  (@{$params->{"RATIONAL-COEFFS-DENUM"}})
    {
      $denumValues .= "<V>" . $_ . "</V>\n";
    }

    #COMPU-METHOD is of type RatFunc
    $ratCoeff = Create_MSR_Element('SW-COMPU-RATIONAL-COEFFS',  {
                'SW-COMPU-RATIONAL-COEFFS-NUMERATOR-VALUE'    =>  $numValues,
                'SW-COMPU-RATIONAL-COEFFS-DENUMERATOR-VALUE'  =>  $denumValues,
                                                                });
    InsertElement('SW-COMPU-RATIONAL-COEFFS', $ratCoeff, \$compuScale);
  }

  $compuMethod = Create_MSR_Element('SW-COMPU-METHOD',
                                {
                                 'SW-COMPU-METHOD-SHORT-NAME'   => $params->{"SHORT-NAME"},
                                 'SW-COMPU-METHOD-LONG-NAME'    => $params->{"LONG-NAME"},
                                 'SW-COMPU-METHOD-ID'           => CreateID($params->{"SHORT-NAME"}),
                                 'SW-COMPU-METHOD-CATEGORY'     => $params->{"CATEGORY"},
                                 'SW-COMPU-METHOD-UNIT-REF'     => $params->{"SW-UNIT-REF"}
                               });

  if($params->{"DIRECTION"} eq "INT-TO-PHYS")
  {
    $content = Create_MSR_Element('SW-COMPU-INTERNAL-TO-PHYS', {});
    InsertElement('SW-COMPU-SCALE', $compuScale, \$content);
    InsertElement('SW-COMPU-INTERNAL-TO-PHYS', $content, \$compuMethod);
  }
  else
  {
    $content = Create_MSR_Element('SW-COMPU-PHYS-TO-INTERNAL', {});
    InsertElement('SW-COMPU-SCALE', $compuScale, \$content);
    InsertElement('SW-COMPU-PHYS-TO-INTERNAL', $content, \$compuMethod);
  }
  InsertElement('SW-COMPU-METHOD', $compuMethod, \$pavast_cont);
  InsertElement('SW-COMPU-METHOD', $compuMethod, \$pavacoin_cont);
}

####################################################################################################
# AddTabVerb
#   Adds a verbal table to the PaVast
# $_[0] Pointer to hash with values
####################################################################################################
sub AddTabVerb
{
  my  ($self, $params) = @_;
  my  $compuMethod ;
  my  $category;
  my  $content;
  my  $compuScale;
  my  $compuConst;
  my  $ratCoeff;
  my  $numValues    = "";
  my  $denumValues  = "";
  my  $cmRef        = "";
  my  @array;

  #Check parameter values and replace non-existing with default values...
  CheckParams("TAB-VERB", \$params);
  #Create the compumethod
  $compuMethod = Create_MSR_Element('SW-COMPU-METHOD',
                                {
                                 'SW-COMPU-METHOD-SHORT-NAME'   => $params->{"SHORT-NAME"},
                                 'SW-COMPU-METHOD-LONG-NAME'    => $params->{"LONG-NAME"},
                                 'SW-COMPU-METHOD-ID'           => CreateID($params->{"SHORT-NAME"}),
                                 'SW-COMPU-METHOD-CATEGORY'     => $params->{"CATEGORY"},
                                 'SW-COMPU-METHOD-UNIT-REF'     => $params->{"UNIT-REF"}
                               });
  $cmRef = Create_MSR_Element('OWNED-SW-COMPU-METHOD-REF',
  								{
  									'SW-COMPU-METHOD-REF' => 	$params->{"SHORT-NAME"},
  								}
  							 );

  #Create the content element
  $content = Create_MSR_Element('SW-COMPU-INTERNAL-TO-PHYS', {});
  #Add scales for each entry
  foreach my $value (@{$params->{VALUES}})
  {
    if($value->{"V"} ne "" and $value->{"VT"} ne "")
    {
      $compuScale = Create_MSR_Element('SW-COMPU-SCALE', {});
      #COMPU-METHOD is of type
      my  $lowerLimit = Create_MSR_Element("LOWER-LIMIT", {
                                                      'LOWER-LIMIT-VALUE' => $value->{"V"}
                                                      });
      my  $upperLimit = Create_MSR_Element("UPPER-LIMIT", {
                                                      'UPPER-LIMIT-VALUE' => $value->{"V"}
                                                      });

      #Get name for verbal conversion
      my  $verbal = Create_MSR_Element( "SW-COMPU-CONST",
                                        {
                                          'SW-COMPU-CONST-VALUE'  =>  "<VT>" . $value->{"VT"} . "</VT>",
                                        }
                                      );

      #Insert the limits and the verbal text into the scale
      InsertElement("UPPER-LIMIT", $upperLimit, \$compuScale);
      InsertElement("LOWER-LIMIT", $lowerLimit, \$compuScale);
      InsertElement("SW-COMPU-CONST", $verbal, \$compuScale);
      #Add the scale to the content
      InsertElement('SW-COMPU-SCALE', $compuScale, \$content);
    }
  }
  #Add the content to the compumethod ahd this one on PaVaSt and PaCoIn content
  InsertElement('SW-COMPU-PHYS-TO-INTERNAL', $content, \$compuMethod);
  InsertElement('SW-COMPU-METHOD', $compuMethod, \$pavast_cont);
  InsertElement('SW-COMPU-METHOD', $compuMethod, \$pavacoin_cont);
  InsertElement('OWNED-SW-COMPU-METHOD-REF', $cmRef, \$pavast_cont);
  InsertElement('OWNED-SW-COMPU-METHOD-REF', $cmRef, \$pavacoin_cont);

  #Add the system constant into the export section
  if($params->{DOEXPORT})
  {
    $self->AddExport({
                      'TYPE'                =>  "COMPU-METHOD",
                      'SHORT-NAME'          =>  $params->{"SHORT-NAME"},
                     });
  }

}

####################################################################################################
# AddSystemConst
#   Adds a system constant to the PaVaSt
# parameters: 0: Pointer to hash with values
####################################################################################################
sub AddSystemConst
{
  my  ($self, $params) = @_;
  my  $sysConst;
  my  $value;

  #Check parameter values and replace non-existing with default values...
  CheckParams("SYSTEM-CONST", \$params);

  $sysConst = Create_MSR_Element('SW-SYSTEMCONST',  {
                      'SW-SYSTEMCONST-COMPU-METHOD-REF'     => $params->{"COMPU-METHOD"},
                      'SW-SYSTEMCONST-CALIBRATION-ACCESS'   => $params->{"CALIBRATION-ACCESS"},
                      'SW-SYSTEMCONST-SHORT-NAME'           => $params->{"SHORT-NAME"},
                      'SW-SYSTEMCONST-BASE-TYPE-REF'        => $params->{"BASE-TYPE"},
                      'SW-SYSTEMCONST-LONG-NAME'            => $params->{"LONG-NAME"},
                      'SW-SYSTEMCONST-ID'                   => CreateID($params->{"SHORT-NAME"})
                                                    });

  if($params->{"CATEGORY"} eq "CODED")
  {
    #Coded value
    $value = Create_MSR_Element('SW-VALUES-CODED',  {
                                  'SW-SYSTEMCONST-VALUE-CODED' => "<V>" . $params->{"VALUE"} ."</V>"
                                                    });
      InsertElement('SW-VALUES-CODED', $value, \$sysConst);
  }
  else
  {
    if($params->{"COMPU-METHOD"} eq "")
    {
      print STDOUT  "No COMPU-METHOD given for this system constant!!!!!\n";
    }
    else
    {
      #Physical value
      $value = Create_MSR_Element('SW-VALUES-PHYS',  {
                                    'SW-SYSTEMCONST-VALUE-PHYS' => "<V>" . $params->{"VALUE"} ."</V>"
                                                      });
      InsertElement('SW-VALUES-PHYS', $value, \$sysConst);
    }
  }
  my $SysConstRefTxt = Create_MSR_Element("OWNED-SW-SYSTEMCONST-REF",
                                            {
                                              'SW-SYSTEMCONST-REF' => $params->{"SHORT-NAME"}
                                            });

  InsertElement('SW-SYSTEMCONST', $sysConst, \$pavast_cont);
  InsertElement('OWNED-SW-SYSTEMCONST-REF', $SysConstRefTxt, \$pavast_cont);

  InsertElement('SW-SYSTEMCONST', $sysConst, \$pavacoin_cont);
  InsertElement('OWNED-SW-SYSTEMCONST-REF', $SysConstRefTxt, \$pavacoin_cont);
}


####################################################################################################
# AddDataConstraints
#   Adds data constraints to the PaVast
# parameters: 0: Pointer to hash with values
####################################################################################################
sub AddDataConstraints
{
  my  ($self, $params) = @_;
  my  $constraint;

  #Check parameter values and replace non-existing with default values...
  CheckParams("DATA-CONSTRAINT", \$params);

  $constraint = Create_MSR_Element('SW-DATA-CONSTR',  {
                            'SW-DATA-CONSTR-ID'                 =>  CreateID($params->{'SHORT-NAME'}),
                            'SW-DATA-CONSTR-LONG-NAME'          =>  $params->{'LONG-NAME'},
                            'SW-DATA-CONSTR-SHORT-NAME'         =>  $params->{'SHORT-NAME'},
                            'SW-DATA-CONSTR-SCALE-LOWER-LIMIT'  =>  $params->{'LOWER-LIMIT'},
                            'SW-DATA-CONSTR-SCALE-UPPER-LIMIT'  =>  $params->{'UPPER-LIMIT'}
                                                      });

  InsertElement("SW-DATA-CONSTR", $constraint, \$pavast_cont);
  InsertElement("SW-DATA-CONSTR", $constraint, \$pavacoin_cont);
}

sub AddExport
{
  my ($self, $params) = @_;
  my  $type = $params->{TYPE};

  $type = "SYSTEMCONST" if($type eq "SYSTEM-CONST");


  my $ref = Create_MSR_Element("EXPORTED-SW-" . $type . "-REF",
                                          {
                                            "SW-" . $type ."-REF" => $params->{"SHORT-NAME"}
                                          });
  InsertElement("EXPORTED-SW-" . $type . "-REF", $ref, \$pavast_cont);
  InsertElement("EXPORTED-SW-" . $type . "-REF", $ref, \$pavacoin_cont);
}

sub AddImport
{
  my ($self, $params) = @_;
  my  $type = $params->{TYPE};

  $type = "SYSTEMCONST" if($type eq "SYSTEM-CONST");


  my $ref = Create_MSR_Element("IMPORTED-SW-" . $type . "-REF",
                                          {
                                            "SW-" . $type ."-REF" => $params->{"SHORT-NAME"}
                                          });
  InsertElement("IMPORTED-SW-" . $type . "-REF", $ref, \$pavast_cont);
  InsertElement("IMPORTED-SW-" . $type . "-REF", $ref, \$pavacoin_cont);
}

####################################################################################################
# Create_MSR_element
#   Creates an MSR element
# parameters: 0: Type of MSR element
#             1: Pointer to parameter hash
#
# Returns the created string
####################################################################################################
sub Create_MSR_Element
{
  my  ($type, $params)  = @_;
  my  $key;
  my  $string = "";
  my  $replace;

  if(!exists($msrTemplate->{$type}))
  {
    print STDOUT  "ERROR - Type $type doesn't exist in MSR template!!!\n";
  }
  else
  {
    #Get template
    $string = $msrTemplate->{$type};
    foreach $key (keys %{$params})
    {
      $replace = $params->{$key};
      $string =~ s/##$key##/$replace/;
    }
  }
  return $string;
}


####################################################################################################
# InsertElement
#   Inserts the given element at the given position in the MSR structure
# parameters: 0: Search string
#                      1: Replace string
#                      2: Pointer to MSR structure
####################################################################################################
sub InsertElement
{
  my  ($search,  $replace,  $destination) = @_;
  #Build search string
  $search = "<!--" . $search . "-->";
  $$destination =~ s/$search/$replace/g;
}

####################################################################################################
# SysConstQuickGen
# Creates many system constants quickly by simply receiving  an array of predefined system constants in the following format:
#
# Returns noting
####################################################################################################
sub SysConstQuickGen
{
  my  ($self, $ptLstSysConst) = @_;

  #Loop all system constants defined above
  foreach my $sysConst (@$ptLstSysConst)
  {
    #Create each system constant in above list
    $self->AddElement({
                        'TYPE'                =>  "SYSTEM-CONST",
                        'SHORT-NAME'          =>  $sysConst->{name},
                        'COMPU-METHOD'        =>  $sysConst->{cm},
                        'CALIBRATION-ACCESS'  =>  "READ-ONLY",
                        'BASE-TYPE'           =>  $sysConst->{type},
                        'VALUE'               =>  $sysConst->{value},
                        'CATEGORY'            =>  $sysConst->{category},
                      });
    if($sysConst->{exp} == 1)
    {
      #Add the system constant into the export section
      $self->AddExport({
                        'TYPE'                =>  "SYSTEM-CONST",
                        'SHORT-NAME'          =>  $sysConst->{name},
                       });
    }
  }

}




####################################################################################################
# GetPaVaSt
#   Returns the PaVaSt string
####################################################################################################
sub GetPaVaSt
{
  ##################################################################################################
  #Before returning the PaVaSt content, clean up all empty references, this is required in new
  #EOS checker
  ##################################################################################################

  #List of all MSR items to be cleaned
  my  @lst = qw(SW-CALPRM-REF SW-COMPU-METHOD-REF SW-DATA-CONSTR-REF SW-SERVICE-REF SW-SYSTEMCONST-REF SW-VARIABLE-REF);
  #List of all SW-FEATURE categories where the items shall be cleaned
  my  @cats = qw(EXPORTED OWNED IMPORTED);
  #Loop all categories and items
  foreach my $cat (@cats)
  {
    foreach my $key (@lst)
    {
      my  $find = "<" . $key . "S>\n* *<!--" . $cat . "-" . $key . "-->\n* *<\/" . $key . "S>";
      $pavast_cont =~ s/$find\n//s;
    }
  }

  $pavast_cont =~ s/##.*##//g;
  return $pavast_cont;
}

####################################################################################################
# GetPaVaCoIn
#   Returns the PaVaCoIn string
####################################################################################################
sub GetPaVaCoIn
{
  ##################################################################################################
  #Before returning the PaVaSt content, clean up all empty references, this is required in new
  #EOS checker
  ##################################################################################################

  #List of all MSR items to be cleaned
  my  @lst = qw(SW-CALPRM-REF SW-COMPU-METHOD-REF SW-DATA-CONSTR-REF SW-SERVICE-REF SW-SYSTEMCONST-REF SW-VARIABLE-REF);
  #List of all SW-FEATURE categories where the items shall be cleaned
  my  @cats = qw(EXPORTED OWNED IMPORTED);
  #Loop all categories and items
  foreach my $cat (@cats)
  {
    foreach my $key (@lst)
    {
      my  $find = "<" . $key . "S>\n* *<!--" . $cat . "-" . $key . "-->\n* *<\/" . $key . "S>";
      $pavacoin_cont =~ s/$find\n//s;
    }
  }

  $pavacoin_cont =~ s/##.*##//g;
  return $pavacoin_cont;
}

####################################################################################################
# GetPaCoIn
#   Returns the PaCoIn string
####################################################################################################
sub GetPaCoIn
{
  $pacoin_cont =~ s/##.*##//g;
  return $pacoin_cont;
}


####################################################################################################
# GetPaVaLa
# $self $_[0] Object itself
# $lang $_[1] Language information
#
#   Returns the PaVaLa string
####################################################################################################
sub GetPaVaLa
{
  my ($self, $lang)  = @_;

  # Temporary vars
  my $pavala          = "";                      # Reset $pavala
  my $temppavala_cont = "$pavala_cont";          # Copy pavala raw format to temp. var
  my $string          = "";                      # Loop variable $string
  my $arrarref;                                  # Reference to language specific array

  # Detect language
  SWITCH:
  {
    if("$lang" eq "EN") { $arrarref = \@pavalaData_en_a; last SWITCH; }
    if("$lang" eq "DE") { $arrarref = \@pavalaData_de_a; last SWITCH; }
    if("$lang" eq "FR") { $arrarref = \@pavalaData_fr_a; last SWITCH; }
    if("$lang" eq "IT") { $arrarref = \@pavalaData_it_a; last SWITCH; }
  }

  # Iterate over all elements and generate string containing pavala structures
  foreach $string (@$arrarref)
  {
    $pavala .= $string;
  }

  # Replace marker by generated pavala structures
  $temppavala_cont =~ s/<\/PAVALA_STRING\/>/$pavala/g;

  # Return result
  return $temppavala_cont;
}


####################################################################################################
# GetDate
#   Returns the actual date and time, depending on parameter
# parameters: 0: Option parameter:
#         1: Return Date
#         2: Return Time
#         3: Return Date + Time
####################################################################################################
sub GetDate
{
  my $opt  =  $_[0];
  my @Date = localtime(time());

  my $TimeStamp;

  if(($opt & 1) eq 1)
  {
    $TimeStamp =
                  ($Date[5]+1900). "-".
                  TwoDigits($Date[4]+1). "-".
                  TwoDigits($Date[3]);
  }
  if((($opt >> 1) & 1) eq 1)
  {
    $TimeStamp .= " " .
                  TwoDigits($Date[2]). ":".
                  TwoDigits($Date[1]). ":".
                  TwoDigits($Date[0]);
  }

  return $TimeStamp;
}


####################################################################################################
# CreateID
#   Creates an ID string from the given text. If no text is given, than the ID is created from
#   an incremental counter.
# parameters: 0: Text
# Returns the created string which looks like this:
#   ID_ + Text
####################################################################################################
sub CreateID
{
  my  $text = shift;
  if($text eq "")
  {
    $text = $Counter ++;
  }
  $text =~ s/\s/_/g;
  return $MSR_ID . "_" . $text;
}


####################################################################################################
# AddPavalaElements
#   This is a wrapper function for AddPavalaElement. Argument given to this function has to be an
#   array reference (AddPavalaElements(\@pavalaData_a))
# parameters: 0: Pointer to array with all elements
####################################################################################################
sub AddPavalaElements
{
  my ($self, $params) = @_;
  my $param;

  # Iterate over all elements of array
  foreach $param (@{$params})
  {
    # Call AddPavalaElement for each element that is in the array
    AddPavalaElement($self, \%{$param});
  }
}


####################################################################################################
# AddPavalaElement
#   Adds an element to PaVaLa string and adds current SW-VARIABLE to array.
# parameters: 0: Object itself
#                      1: Pointer to parameter hash
####################################################################################################
sub AddPavalaElement
{
  my ($self, $params) = @_;

  # Create Pavala content

  ###############
  # Language EN #
  ###############
  my $pavalaSWVarEn = "";
($pavalaSWVarEn .= <<"CONTENT");
             <SW-VARIABLE>
                <LONG-NAME>$params->{"LONG-NAME"}->{"EN"}</LONG-NAME>
                <SHORT-NAME>$params->{"SHORT-NAME"}</SHORT-NAME>
                <CATEGORY>$params->{"CATEGORY"}</CATEGORY>
             </SW-VARIABLE>
CONTENT
  push @pavalaData_en_a, ("$pavalaSWVarEn");       # Add current SW-VARIABLE to array

  ###############
  # Language DE #
  ###############
  my $pavalaSWVarDe = "";
($pavalaSWVarDe .= <<"CONTENT");
             <SW-VARIABLE>
                <LONG-NAME>$params->{"LONG-NAME"}->{"DE"}</LONG-NAME>
                <SHORT-NAME>$params->{"SHORT-NAME"}</SHORT-NAME>
                <CATEGORY>$params->{"CATEGORY"}</CATEGORY>
             </SW-VARIABLE>
CONTENT
  push @pavalaData_de_a, ("$pavalaSWVarDe");       # Add current SW-VARIABLE to array

  ###############
  # Language FR #
  ###############
  my $pavalaSWVarFr = "";
($pavalaSWVarFr .= <<"CONTENT");
             <SW-VARIABLE>
                <LONG-NAME>$params->{"LONG-NAME"}->{"FR"}</LONG-NAME>
                <SHORT-NAME>$params->{"SHORT-NAME"}</SHORT-NAME>
                <CATEGORY>$params->{"CATEGORY"}</CATEGORY>
             </SW-VARIABLE>
CONTENT
  push @pavalaData_fr_a, ("$pavalaSWVarFr");       # Add current SW-VARIABLE to array

  ###############
  # Language IT #
  ###############
  my $pavalaSWVarIt = "";
($pavalaSWVarIt .= <<"CONTENT");
             <SW-VARIABLE>
                <LONG-NAME>$params->{"LONG-NAME"}->{"IT"}</LONG-NAME>
                <SHORT-NAME>$params->{"SHORT-NAME"}</SHORT-NAME>
                <CATEGORY>$params->{"CATEGORY"}</CATEGORY>
             </SW-VARIABLE>
CONTENT
  push @pavalaData_it_a, ("$pavalaSWVarIt");       # Add current SW-VARIABLE to array
}


####################################################################################################
# TwoDigits
#   Expands a date or time to two digits, if it's single digit.
# parameters: 0: Date or time
####################################################################################################
sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }


####################################################################################################
# ReadTemplate
####################################################################################################
sub ReadTemplate
{
  my  $retVal = "";
system "dir";
  if(not open(FILE, "< .\\_conf\\scripts\\conf_msr_gen.tpl"))
  {
    die "Can't open conf_msr_gen.tpl";
  }
  else
  {
    my  @Content;
    my  $Content;
    @Content = <FILE>;
    close(FILE);

    $Content = "@Content";
    $retVal = eval($Content);
  }
  return $retVal;
}


####################################################################################################
# Servuuus
####################################################################################################
sub Servuuus
{
print STDOUT
'M#MMHMHqmkkHmkHMMMMMMMMMMMMMMMMMMMMMMMMMMNXrrrrrwrI+;????zzzzvwMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMHMNHHkHkqqHMMMMMMMMMMMMMMNMMMMMMMMMM#wrrrrrrrI;;;???zvvzvwMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMH@MHHH@MHH@MMMHHMMMMMMMMMMMMMMMMM@HvrrrttrvI;;????OvvvvwMMMMMMMMMMMMMMMMM' . "\n" .
'MMHMMMMMMM@HHM@H@@HHMMMMMNHqHM##MNMMMMMHMHrrrwrwwwz++++??OrvvvdMMMMMMMMMMMMMMMMM' . "\n" .
'M@MMMMMMMMMMM@MMM@MMM@HMMMg@HMMMMMMMMMHMMNQmNNNMMMMNQNqNNQmkyvdMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMHM#MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMNNMMMMMMMMMMMMMMMM#MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMM#M##MH#MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMN#MNMMMMMNMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMNMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMM##MMMN###MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMNMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMNNMNNNNNMqHMMMMMMMMMMMMMNMMNMMMMMMMMMMMMMMM@MMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMNNMMMNMNHNMMMMMMMMMNN##MHHMMMMMMMMMMMMMMMMHHHHMMMMMMMMMHWWMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMNMMMMMMMMMMMMMMMMMM#MMHHMHM@HHHHWWWWWWUUVz+!!??OUVWWWWHHHHyMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMNNNMMMMMMMMMMMMMMNN###HHHM@HHpyXXuuXwOlz;:^`....^`!++1OHHWWWMM' . "\n" .
'MMMMMMMMMMMMMMMMMMNNMB"""4MMMMMMMMMMNMHHHHMH@HHpWXXzvOzrI+?+^^...^^^^^```vNWHWMM' . "\n" .
'MMMMMMMMMMMMMMMMMMNNMN+ `JMMMMMMMMM###H#HHM@MHqpWWXvOtlrtz?+.^......^^^^^`vHSdMM' . "\n" .
'MMMMMMMMMMMMMMMMMMNNMMN,.MMMMMMMMMMMMMHHMHMM@HqpfXXwrtltO=z++.......^^.^^^?WWOMM' . "\n" .
'MMMMMMMMMMMMMMMMMMNMNMMNJMMMMMMMMMM#MHHHHHHMM@HHWXuvrrtzl=?++.^^...^.^^^^^?vWVdM' . "\n" .
'MMMMMMMMMMMMMMMMMMNNMMMMMMMMMMMMMMMHHHMHMHMM@MHbWXwtOOOl==??;+^^^^^^^^:^^:?zuwdM' . "\n" .
'MMMMMMMMMMMMMMMMMNMNMMMMMMMMMMMMHHHHMHHMH@@@HHkWXXrz11+?z?;;;::^`^^^^^:^^:+wuwdM' . "\n" .
'MMMMMMMMMMMMMMHB""7!` ..,MMMMMMMHHM###MHM@@MgqkWWXwz+;;;;+;;+:`^``.^^^^:.:+wXXMM' . "\n" .
'MMHB""=!` ```````````.MMNMMMMMMHMHHHMMMMMMMNNNHHWWWAzz+;+;;?;;.^^...^^^^:?+XkdMM' . "\n" .
'....................JM#MHMMMMMMHHHHMMMMMMMMMMMMMMMNHkwzzz=+11++:^...^^^:::jXWMMM' . "\n" .
'^^^^^^^^^^^^^^.JzwwzdMNN#MHHMMHHHHHN##HMMMMMM#MMMMMMMkXwOlzwwuu&&+++.+,^::jWWMMM' . "\n" .
'^^^^^^^^^^:..?+dQkkXXMMMMMMM@@MHHH#NMMMMMMMMMMMMMMMMMHWWXwwXbHNMMMMHHkko.:dSZVUU' . "\n" .
'```^^^^^:^::`!!+????1MMMMMM#@@MHM#MNNMMMMMMMMMMMMMMMMMWC1OXWHNNNNNkWWWHS:,0++ttt' . "\n" .
'     ^^^^^^^^^^^^^^^^MMMMMMM@@MHH#HHMHNMHMHMHH@MMNMMNMC``zWMNMMMN#TNHktz^Ju+zrrt' . "\n" .
'    ..`````````.^.^^^dMMMMNMMHMHMHHMHHHHHMMMMMMHMMNMMRz..?OWmHHMBIzOVC+!^dSzrrrr' . "\n" .
'            ` .......`MH##MMMM@@HHH@HHWXXzXXUUWHMN#MMHz+.``4HHHkwO1+++`^.Zzwwwwr' . "\n" .
'       ....` .^.^..^.:TMM##MHM@@HH@HHqkyXvrwwXWHM##MHMk!.^..??7C?!``^^^^`+zzuzzz' . "\n" .
'   `` +!!+:`...+^?.^;;+?TWH@M@@@@MHMHHHWXXXXWWMMMMHHMMS:^^.^.^^^^^...^^.?wuuuuzz' . "\n" .
'      ......`^^^^^^.^^.^..Hg@@H@H@M@@@HkWWHHMMMHMMMMMHI! ^+&+++.....^^^+??7OVVXX' . "\n" .
'wOywwwwwwwwwwXXkkkkkkkkkkXH@M@H@HHHH@MHH@HMMMNMH@MHHMHI+ .^?OXyz+..^^^^`?+:...^^' . "\n" .
'YYYYYYYYYYYYYYYYYYYYTYYTT4H@@M@MHHMH@MMMMNNMNMNMMNM@HWw+...`+vHkO+..:^..::.;++j&' . "\n" .
'...........^.^^^^.^^^^^^JWHMH@HHHHHH@MN#MMNNMMMMMMMMNqHZzv+^^++TSI+;+````!??1T9H' . "\n" .
'```......^......^^.^.^^`OH@MHHHHHMH@H@MNMMM#MMMMMMMMMH0Cz;+.+1zzlOz;!?+.++.... .' . "\n" .
'````........^..^..^.^.^^J@HHHHHMHHMHHHHHHMMMMMMMMMHkyO++!::+1QkkI+;;`` . .  ``?!' . "\n" .
'`.``.............^.^.^^.HHHM##HHHHHHMHHHHHHHMMMMMMMHMNNmmyv?1ZZ1;+;!   `' . "\n" .
'`````..................JHHM#NN#N#######MHMMM@M@@Nkwzlz+?!`^:+11;?;;.``     .`?++' . "\n" .
'````````.`....... ...JgHH###NNNNN#####NNMH@MMMMHqmHW0Zz+.^^:+????+??` Ji.+..  .' . "\n" .
'``````````````..gMMMMMMHHMH##NNMNNMNNMMH#M@HHHHHHWU0Oz+::^^.+??=zz11+++.......+1' . "\n" .
' ` ` `  ` ..+dNHMMMMMMM##M#MNMMMNNNM###MM#MMkkXrvz?+.^^^^^.?+1v`??7TTXAAwzzz=1++' . "\n" .
'  `  ..JkNNMMMNMMMMMMMM#H###MNNNNNNN###M#MM#MNkOz+zz+..^..?1z:....   ` ` `??7TTU' . "\n" .
'..ukHMMNMMMMNMMMMMMMMMMM#HHMM#NNMMNM#N####MHMMMHkXkkwz++++Oz:?z+zIz....      `..' . "\n" .
'k@NMNNMMMMMMMMMMMMMMMMMMMHH##NNNNNMMMNNNHHMHHM@MHH@HkkkXVC+!?;z:zOOtwwyI1....`T9' . "\n" .
'MMMMMNMMMMNMMMMMMMMMMMMMMMMHM##N#NNNNNMNNM#H@@M@@mqqWW0C++::J1zz+zwOOwyzzO?1zO++' . "\n" .
'NMMMNMMMMMMMMMMMMMMMMMMMMMMMHHHHMMN#MNNNNNM#HM@HHH9Vz?+:::^J6+OI;+OzXrwXzZIzzwOO' . "\n" .
'M#MMMNMMMMMMMMMMMMMMMMMMMMMMMMHHHH#H##MMMMMMHHWUOz+!+;:^^^JI1+wI++zdZIOXHzrOzwwz' . "\n" .
';;;;;;;;+;??====zMMK=?==??+..........,+;++;;;;;;;;;;;;;;;;;;;;;;;;???????=====lz' . "\n" .
';;;;;;;??????==?zMMb=?????????;?;;;;;;;;;;;;;;;;;;;;;;;;;;;;;?;;????=??=====lzlt' . "\n" .
'gggggggggggggggagMMbzzzzzzz+111++++++?;;+;;??;???????????????????1zl===ll=lllttr' . "\n" .
'MHHHHHHMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM6=l=lllllttr' . "\n" .
'....?+++++=llOOOOZVVVUVUVTUTTTTTTTT7T7TTYTTTTTYYYYYYYYYYYYYYYYYYYYY9====l=llOtrr' . "\n" .
'uuuzzuzzuuzuzzvzzuzzzvzvvwzXZZyXXuuXXwXXQmQggNQdNROttttllttlttttwZZZllll=llzrtrr' . "\n" .
'kkXkXXXwwuwXuuuzzzuzuwXZXXWVVffWyWXQNMMMMMMMMMMMMMHAQylllllltttrXySll=lllllOtrvv' . "\n" .
'1111111111777CCCCCCOTUUU9UU99WqNNMMMMMMMMMMMMMMMMMMMMKOOTTTTTUVUWH9lll=llllrtrrv' . "\n" .
';;;;;;;;;;;;;;;;;;+1=llllllzgMMMMMMMBUOOXMMNMMMMMMMMMNp++;;;;;;1llllllllllOtOrrr' . "\n" .
';;;;;;;;;;;;;;;;;+llllllllwdMMMMMBVC+;;++vWHMMHMMMMMMMMNAs+?;?+uQytOllllllOtrrrv' . "\n" .
';;;;?;?;;;;;;;;;+zlllllllzdNMMMBC!+:::;;;++zOz1zOUHMMMMMMNmJ.JNMMEOlllltOltrrrrv' . "\n" .
';;??;;;?;?;??;??1ltttttttdNMMM$```^^:::::::!:;;;??=wWMMMMMNQMMMNM0llllltlttrrrrv' . "\n" .
';;;?;?;;?;;?;?;?ztttttttrdMMM!`..^^`::::::::::;;;11zwUMMMMMMMMMMNllltllltttrrrvr' . "\n" .
';?;;;;?;?;;;?;;?ztrrrrrrwXNHC`` .^^^::+::::::::;;??=zOUMMMMMMMMMEtltllttOtrrrvvv' . "\n" .
'mugxQx+??????;??zrrrvvvvvdMH! ` ^^.^.^^:^::^::;;;;+1=zdMMMMSzvTMZtttltttrtrvvvvv' . "\n" .
'UMMM0dkZz???????zvvzzzzzXdMD...Jggggggx+.^`^^:+++++?=zwMMMNTTTMEttltttttrrrrvvzz' . "\n" .
'KzvrtwSZ=??????1zzuuuuuuudMb.`7YwwVHMMMRc:^:?jdQNNmQmzOMMM=7777Ilttttttrrrrvvzzz' . "\n" .
'MXrttwXZz=?===zwwuuuZZuI+dF .??ZumqmmkyXk+.+jkWHHHBHMMmdMF     zltttrttrrrvvzzuu' . "\n" .
'XzvrrwXZll===zXyZZyZZyrd3H:  `^1++vU8W9zdI1dKWWNNmmywHHdM`   ..ttttrtrrrrvvzzuuu' . "\n" .
'VOvzzzVCz1111zXWWWZZZZrlJE`  ``:1++++1OZv++zHkXUTBWM$vOdHX+...jrttrttrwrzzzzuuuu' . "\n" .
'+          ` .^^::::^^.?dD` ` ``::::++;++:+zXZ0&uAswVzzdEHRzz&ggmyrtrrvzzzuuuuuu' . "\n" .
'+;       ` `...^^:^:^^`:J$.....^:`:+.??....jwI??;++=zOwd3WSHgHHHMMMWwwuuXuXQQQQQ' . "\n" .
'+ae ````  ```.^^^::^^...+c`..^:::.::;+OT8zdMXI+;+;;1zrwNz0WHWUU0VVOOz1zOO+?zUHgg' . "\n" .
'?73       ``...^^^:^:?XJ!+...::::?;++11z1zOX0Oz+;+?zwzXUwOv11++++++++++??1jMMNMM' . "\n" .
'``    ` .^.`..^^^^^^^`!?TD:;:::::+??+++&1==zwOOlz;=zzXWOc` ````^^:^:::::++jWHMMM' . "\n" .
'........J,...^^^^^^:^^....;;+;::?+zTHWBWdKWWmmyOOzzwuXU6z..^::+...^^.:+++1zdMMMN' . "\n" .
'!!??1l?775.^^^^^^^^^^^^`=l1+;++;+;;;;++zzOzOUVI?11zwXf:?+1+++zOz+++:::;;?=jHNMMM' . "\n" .
'gggNNNNNRl  ...`:^:^^^^`ldMRz+;++?;;;:;+z=??1llzzwXXWo+&&zzwAAAZC^?++;??1dNMMMMM' . "\n" .
'NNNNNmHMMD^^^^^^::^:^^^`zdM5?wzz+1++;??+++zzzwwwwXXW1???????11z++++?zzluZMMMMMMM' . "\n" .
'NNMMMMMMH5^^^^:^?++.++++zzG2++ZWAwzzzzz+z1zdSXXkWNMXggggagaukw21zzuuwWQNdMMMMMMM' . "\n" .
'MH"WM8+:?+^:^^^:++.++XWHkxgK:+++OWHQQkkkkWWHNNMMHkzXNMNgNNmmQQKQdHHHHHkHMMMMMMMM' . "\n" .
'??TW$;;::+:::::^?++zzdQNNMMN::+++?1vZHMMMMMMHHUUrOrQMMMNmZVMMNNkkWMMMMMgHXWWHMMM' . "\n" .
':!`J=+;;;++++++zdgNMMMMMMMMH:::;???zzz11zOwXXwOOlOOdMMMMMMNgv1dHWfpbbHHgMgHHgMMM' . "\n" .
'. ` .zXAggQkQgMMMMMMMMMMMSMHc:::;+1=zOzzwzwUZI1=lOdMMMdMMMMMMNNHHkpbkHggKtrrrvzX' . "\n" .
'!   .wXWNNMMMMMMMMMMMMMMMPMNz+::;;?+1==zzzz1???=zwNMMWMMMMMMMMMMMNkWqggHRtttrvvw' . "\n" .
'  ..JgMMMMMMMMMMMMMMMMMMMNdMR1z+;;+;??;????;;?=OQMMMQMMMMMMMMMMMMMMMNNggkOwrrrrw' . "\n" .
'+jgMMMMMMMMMMMMMMMMMMMMMMMpdMN,1+,^++;+;++++;?uMMM8qMMMMMMMMMMMMMMMMMMMMMMMMMMKI' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMmdMNg.?!:+.,:^``?jMMM5qMMMMMMMMMMMMMMMMMMMMMMMMNMTWMH' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMNxTMMa,```` ..MMM8OgMMMMMMMMMMMMMMMMMMMMMMMMMMMMMNx?' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMNxVMMNa.MMMM6OgMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMN' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMNx?HB6uggMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMNggMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
'MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM' . "\n" .
"\n         Welcome to the wonderful and fabulous MSR Generator!!!\n" .
"         The MSR Generator was programmed by the two guys above.\n" .
"                          Guess who they are ;-)\n";

}




#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}

__END__

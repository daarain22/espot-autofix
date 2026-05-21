#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /   /__/
# /__/ /__/ __ / /__ /  /
#
# C O R E
#
####################################################################################################
#

package signals_constants;

#- pragmas and packages
use strict;
use Exporter;




####################################################################################################
# Constants
####################################################################################################
  ##################################################################################################
  # Different types of Signals exist - use this constants to differentiate them
  ##################################################################################################
  use constant SIGNALS_TYPE_NORMAL              => 0; #A "normal" Signal
  use constant SIGNALS_TYPE_VIRTUAL             => 1; #A virtual Signal
  use constant SIGNALS_TYPE_MCSP                => 2; #A Bit Combiner Signal
  use constant SIGNALS_TYPE_ARRAY               => 3; #An Array type Signal
  use constant SIGNALS_TYPE_ONETOONE            => 4; #A normal Signal with 1:1 conversion
  use constant SIGNALS_TYPE_FID                 => 5; #A Signal which reads the Fid status 
  use constant SIGNALS_TYPE_NOLIM_NOUNIT_DSC    => 6; #A Normal Signal which does not limit it's external Value based on External Value range and doesn't have additional unit conversion.
  use constant SIGNALS_TYPE_LIM_NOUNITCONV_DSC  => 7; #A Normal Signal which does not have special unit conversion but limits it's external value.
  use constant SIGNALS_TYPE_BOTH_LIM_UNIT_DSC   => 8; #A Normal Signal which limit it's external Value based on External Value range and have additional unit conversion.
  use constant SIGNALS_TYPE_NOLIM_NOUNIT_DNSC   => 9; #A Normal Signal which does not limit it's external Value based on External Value range and doesn't have additional unit conversion with different DIA,CAN config.
  use constant SIGNALS_TYPE_LIM_NOUNITCONV_DNSC => 10;#A Normal Signal which does not have special unit conversion, limit it's external value and has different DIA, CAN configuration.
  use constant SIGNALS_TYPE_BOTH_LIM_UNIT_DNSC  => 11;#A Normal Signal which limit it's external Value based on External Value range and has different DIA, CAN configuration.
  use constant SIGNALS_TYPE_NOLIM_UNITCONV_DSC  => 12;#A Normal Signal which does not limit it's external Value based on External Value range, has additional unit conversion and same DIA, CAN configuration.
  use constant SIGNALS_TYPE_NOLIM_UNITCONV_DNSC => 13;#A Normal Signal which does not limit it's external Value based on External Value range, has additional unit conversion and different DIA, CAN configuration.
  use constant SIGNALS_USE_ISOSPEC              => 0; #Constant to decide whether the ISOSPEC has
                                                      #to be used for processing or not.
  #Mapping of the signal type to a shortname for reporting
  use constant MapClassTypeLongNames => {
                                          0 =>  "Standard Signal",
                                          1 =>  "Virtual Signal",
                                          2 =>  "Bitcombiner Signal",
                                          3 =>  "Array Signal",
                                          4 =>  "",
                                        };

use constant C_FILE_LINELENGTH          =>  100;
use constant SIGNALS_IMPLEMENT_YES      =>  "YES";        #Value for a implemented signal
use constant SIGNALS_IMPLEMENT_NO       =>  "NO";         #Value for a non-implemented signal
use constant SIGNALS_STRTPOS_OFFSET     =>  7;            #Value needed for data generation
use constant SIGNALS_DIAP_NO            =>  "NO";         #On value for DIAP switch
use constant SIGNALS_DIAP_YES           =>  "YES";        #Off value for DIAP switch
use constant FALSE                      =>  0;            #Value for FALSE
use constant TRUE                       =>  1;            #Value for TRUE
use constant SIGNALS_NORMSTARTVAL       =>  12;           #Minimum quantisation factor
use constant SIGNALS_NORMSTOPVAL        =>  15;           #Maximum quantisation factor
use constant SIGNALS_MAXFACTOR          =>  2**15;        #The factor shall not be bigger than 2^15
use constant SIGNALS_CONVTYPE_LIN       =>  "LINEAR";     #Linear conversion type identifier
use constant SIGNALS_CONVTYPE_REAL_LIN  =>  "LINEAR_F";   #Linear conversion type for Signals which have either real message or real external representation
use constant SIGNALS_CONVTYPE_BIN       =>  "BINARY";     #Binary conversion type identfiert
use constant SIGNALS_CONVTYPE_LINPHYS   =>  "LINEAR_PHYS2INT"; #Phys <-> Int conversion type identfiert

use constant SIGNALS_DIAP_OFFSET        =>  255;          #Offset for non-DIAP signal numbers
use constant SIGNALS_NOTSUPPORTED       =>  0;            #Value for the unsupported signums
use constant SIGNALS_DEFAULTVAL         =>  0;            #Default value for error cases
use constant SIGNALS_STANDARD_TYPE_DIA  =>  "DIA";        #Scale set selector "DIA"
use constant SIGNALS_STANDARD_TYPE_CAN  =>  "CAN";        #Scale set selector "CAN"
use constant SIGNALS_CONVLINTABLE       =>  "const Signals_CnvFormLin_t Signals_CnvTabLin";
use constant SIGNALS_CONVLINTABLE_F     =>  "const Signals_CnvFormLin_f_t Signals_CnvTabLin_F";
use constant SIGNALS_SIGDATATABLE_DSC   =>  "const Signals_SigStructure_DSC_t Signals_Num_DSC_tab";
use constant SIGNALS_SIGDATATABLE_DNSC  =>  "const Signals_SigStructure_DNSC_t Signals_Num_DNSC_tab";
use constant SIGNALS_SIGARRAYDATATABLE  =>  "const Signals_SigArrStructure_t Signals_SigArrStructure";
use constant SIGNALS_FIDTABLE           =>  "const Signals_FIdType_t Signals_Fid_tab";# Table to store List of FIds
use constant SIGNALS_EXTLIMTABLE        =>  "const Signals_ExtLim_t Signals_ExtLim_tab";
use constant SIGNALS_UNITCONV           =>  "const Signals_UnitConv_t Signals_UnitConvparam_tab";

#A list of reasons for not implementing a signal
use constant SIGNALS_REASON_MULTIPLE_DATATYPE =>  0;      #Multiple datatype for array of message
use constant SIGNALS_REASON_NO_IMPL_FOUND     =>  1;      #No implementation  was found for a message
use constant SIGNALS_REASON_MULTIPLEPID       =>  2;      #multiple PID
use constant SIGNALS_REASON_MULTIPLEPID_NOIDX =>  3;      #multiple PID, but not part of a sample signal
use constant SIGNALS_REASON_EXTSIGNUM_RANGE   =>  4;      #External signal number out of range
use constant SIGNALS_REASON_EXTSIGNUM_MULTI   =>  5;      #External signal multiple used

#A list of reasons for not using a message
use constant SIGNALS_MESS_FINE                  => -1;    #No reason to not use the message
use constant SIGNALS_NOMESS_DATATYPE            =>  6;    #The message has no or a nonvalid type
use constant SIGNALS_NOMESS_NOSIGNAME           =>  7;    #No signal name is given for the message
use constant SIGNALS_NOMESS_NO_LABEL            =>  8;    #No label for the message
use constant SIGNALS_NOMESS_SPECIAL_CHARACTER   =>  9;    #Special characters within the message->ANSI!!
use constant SIGNALS_NOMESS_MULTISIGNAME        => 30;    #Several messages use the same sig name

#A list of reasons for not using an implementation
use constant SIGNALS_IMPL_FINE                  =>  -2;   #No reason for not using the implementation
use constant SIGNALS_NOIMPL_NOSIGNAME           =>  10;   #No signal name is given for the message
use constant SIGNALS_NOIMPL_STD_TYPE            =>  11;   #No type for a scale set was given
use constant SIGNALS_NOIMPL_STD_LENGTH          =>  12;   #No length was given for a scale set
use constant SIGNALS_NOIMPL_STD_EXT             =>  13;   #No external representation given
use constant SIGNALS_NOIMPL_STD_EXTMIN          =>  14;   #No Min value for external representation given
use constant SIGNALS_NOIMPL_STD_EXTMAX          =>  15;   #No Max value for external representation given
use constant SIGNALS_NOIMPL_STD_CNV             =>  16;   #No conversion was given for a scale set
use constant SIGNALS_NOIMPL_NOPHYS              =>  17;   #No physical representationo
use constant SIGNALS_NOIMPL_NOPHYSMIN           =>  18;   #No min value for physical representationo
use constant SIGNALS_NOIMPL_NOPHYSMAX           =>  19;   #No max value for physical representationo
use constant SIGNALS_NOIMPL_NOSTANDARD          =>  20;   #No scale set at all
use constant SIGNALS_NOIMPL_CNVLIN_NUM_MISS     =>  21;   #Linear conversion misses the numerator
use constant SIGNALS_NOIMPL_CNVLIN_NUM_MISS_VALB=>  22;   #Value B is missing
use constant SIGNALS_NOIMPL_CNVLIN_NUM_MISS_VALC=>  23;   #Value C is missing
use constant SIGNALS_NOIMPL_CNVLIN_DENOM_MISS   =>  24;   #Linear conversion misses the denominator
use constant SIGNALS_NOIMPL_CNVLIN_DENOM_MISS_VALE=>25;   #Value E is missing
use constant SIGNALS_NOIMPL_CNVLIN_DENOM_MISS_VALF=>26;   #Value F is missing
use constant SIGNALS_NOIMPL_MULTI_DATATYPE      =>  27;   #Usage of multiple datatype
use constant SIGNALS_NOIMPL_NOMESSAGE           =>  28;   #No message was given for an implementation
use constant SIGNALS_NOIMPL_MULTISIG_SAMEPRIO   =>  29;   #More than one implementation with the same prio
use constant SIGNALS_NOIMPL_CNVBIN_TOO_LONG     =>  46;   #The bitfield exceeds the length of 32 Bits
use constant SIGNALS_WRONG_IMPL_STD_LENGTH      =>  47;   #The length of the signal is more than 32 bits.
#Constants FOR THE GENERATOR MODULE
use constant SIGNALS_MODE1PIDARRAY        =>  "Signals_Mode1Pid_CA";
use constant SIGNALS_MODE1SIGNUMARRAY     =>  "Signals_Mode1SigNum_CA";
use constant SIGNALS_MODE1PIDSTARRAY      =>  "Signals_stSrv01SuppPid_CA";
use constant SIGNALS_MODE1PIDSIZE         =>  "Signals_Mode1PidSize_SY";
use constant SIGNALS_EXT_NOT_SUPPORTED    =>  "SIGNALS_EXT_NOT_SUPPORTED";
use constant SIGNALS_SIGNUMINT_NUMMAX     =>  "Signals_NumberSigNumInt_SY";
use constant SIGNALS_SIGNUMINT_NUMMAX_STD =>  "Signals_NumberSigNumIntStd_SY";
use constant SIGNALS_SIGNUMEXT_NUMMAX     =>  "Signals_NumberSigNumExt_SY";
use constant SIGNALS_PID_NUMMAX           =>  "Signals_NumberPID_SY";
#Array of Support Data PIDs
use constant SupportDataPIDs              =>    qw( 00
                                                    20
                                                    40
                                                    60
                                                    80
                                                    a0
                                                    c0
                                                    e0);

#Constraints for PaVaSt
use constant SIGNALS_CONSTRAINT_MODE1PIDARRAY_NAME        => "Signals_PIDArrayConstraints";
use constant SIGNALS_CONSTRAINT_MODE1PIDARRAY_LOWERLIMIT  => 0;
use constant SIGNALS_CONSTRAINT_MODE1PIDARRAY_UPPERLIMIT  => 255;
use constant SIGNALS_CONSTRAINT_MODE1PIDIDX_LOWERLIMIT    => 0;
# hmn2fe: Please note: the upper limit has been chosen at random as an upper limit for PID_IDX
#         validation was needed. There's no real restriction for the upper limit.
use constant SIGNALS_CONSTRAINT_MODE1PIDIDX_UPPERLIMIT    => 255;

#Constants for the priority handling
use constant SIGNALS_PRIODEFAULT        =>  0;            #Minimum and default value for the prio
use constant SIGNALS_PRIOMAXVALUE       =>  2;            #Maxium allowed value for the prio

#Constants for compu method types
use constant SIGNALS_CMTYPE_LINEAR_PHYS2INT   =>  0;      #A linear compumethod from phys to int
use constant SIGNALS_CMTYPE_LINEAR_INT2EXT    =>  1;      #A linear compumethod from int to ext
use constant SIGNALS_CMTYPE_BINARY_INT2EXT    =>  2;      #A binary compumethod from int to ext
use constant SIGNALS_CMFAIL_MULTI             => 40;      #Error reason for multiple existing compu methods
use constant SIGNALS_CONV_MISS_EXISTS         => 41;      #When storing a conv: already exists
use constant SIGNALS_CONV_MISS_NOAPPL         => 42;      #When storing a conv: appl undefined
use constant SIGNALS_CONV_MISS_PHYS_APPL      => 43;      #When storing a conv: phys2int AND appl=yes
use constant SIGNALS_CONV_MISS_NONAME         => 44;      #When storing a conv: No name
use constant SIGNALS_CONV_MISS_TYPE           => 45;      #When storing a conv: No type

#Constant to enable DCC Checks
use constant DCC_CHECK_ENABLE                 => 0;

#Constants for virtual signals
use constant SIGNALS_VIRT_CNCL_NAMEEXISTS     =>  0;      #A signal with this name exists already
use constant SIGNALS_VIRT_CNCL_NAMEEXISTSVIRT =>  1;      #A virtual signal with this name exists...
use constant SIGNALS_VIRT_CNCL_NOFUNCNAME     =>  2;      #No function name given
use constant SIGNALS_VIRT_CNCL_NOLENGTH       =>  3;      #No bit length given
use constant SIGNALS_VIRT_CNCL_WRONGSIGNAME   =>  4;      #Signal name doesn't accord to guidelines
use constant SIGNALS_VIRT_CNCL_UIDMISSING     =>  5;      #uID for a virtual Signal is missing...
use constant SIGNALS_VIRT_SIGNAME_PREFIX      => "Virtual_"; #Prefix for a virtual signal name
use constant SIGNALS_VIRTUAL_PARAM_DEFAULT    =>  0x7FFFFFFF; #Default value if a parameter value is
                                                          #not given
use constant SIGNALS_VIRTUAL_FCT_ADVANCED_DEFAULT => "FALSE"; #default value if no value for advanced
                                                          #virtual signals is given
#Constants for FId Signals
use constant SIGNALS_FID_SIGNAMEEXISTS              =>  0;      #A Fid signal with this name exists...

#Constants for array signals
use constant SIGNALS_ARR_SIGNAME_INCORRECT          =>  0;      #The signal name doesnot comply to ANSI standard
use constant SIGNALS_ARR_NAMEEXISTSARR              =>  1;      #An array signal with this name exists...
use constant SIGNALS_ARR_NOMESS_NAME                =>  2;      #No message name has been given
use constant SIGNALS_ARR_NO_LENGTH                  =>  3;      #Length of the array to be read not given
use constant SIGNALS_ARR_TYPE_MISSING               =>  4;      #Type of the array is not mentioned
use constant SIGNALS_ARR_NOMESS_DATATYPE            =>  5;      #Datatype of the array has not been mentioned
use constant SIGNALS_ARR_MESSNAME_INCORRECT         =>  6;      #The message name doesnot comply to ANSI standard
use constant SIGNALS_ARR_MESSNAME_FORMAT_INCORRECT  =>  7;      #The name of the array is given in the wrong format
use constant SIGNALS_ARR_LENGTH_ZERO                =>  8;      #The number of elements of the array to be read is 0
use constant SIGNALS_ARR_TYPE_INCORRECT             =>  9;      #The array type is not ARRAY or CURVE or MAP
use constant SIGNALS_ARR_DATATYPE_INVALID           =>  10;     #The datatype of the array is not valid.
use constant SIGNALS_ARR_NOSIGNAME                  =>  11;     #Signal name is not given

#uID errors
use constant SIGNALS_UID_ERROR_SIGNALMULTI    => 91;      #A Signal was configured with multiple uiD
use constant SIGNALS_UID_ERROR_DOUBLEUSAGE    => 92;      #Double usage of an uID



use constant SWITCHOFF_INVALID                =>  100;    #ID for warning: SO invalid
use constant SWITCHOFF_LOWPRIO                =>  101;    #ID for warning: SO not in master config

use constant SWITCHOFF_TOBESWITCHEDOFF        =>  1;      #Signal is ought to be switched off
use constant SWITCHOFF_ISSWITCHEDOFF          =>  2;      #Signal was switched off

#List of OBD relevant constants
use constant PID_MINIMUM                      => 1;       #Smallest allowed PID
use constant PID_MAXIMUM                      => 255;     #Largest allowed PID
use constant PID_BITFUNC_RETTYPE              => "uint8"; #Datatype of bit sample function
use constant PIDIMPLTYPE_REL                  => 1;       #PID implementation is relative
use constant PIDIMPLTYPE_ABS                  => 2;       #PID implementation is absolute
use constant SIGNALS_PIDTHRESHOLD             => 90;      #Value for distinction of old and new PIDs
use constant SIGNALS_MAXNUMBEROFPID           => 255;     #Maximum number of PIDs

#List of Constants to determine max value a datatype can hold
use constant SIG_MAXUINT8   => 255;
use constant SIG_MAXSINT8   => 127;
use constant SIG_MAXUINT16  => 65535;
use constant SIG_MAXSINT16  => 32767;
use constant SIG_MAXUINT32  => 4294967295;
use constant SIG_MAXSINT32  => 2147483647;

use constant SIG_MINUINT8   => 0;
use constant SIG_MINSINT8   => (-(SIG_MAXSINT8) - 1);
use constant SIG_MINUINT16  => 0;
use constant SIG_MINSINT16  => (-(SIG_MAXSINT16) - 1);
use constant SIG_MINUINT32  => 0;
use constant SIG_MINSINT32  => (-(SIG_MAXSINT32) - 1);


sub MapPIDImpl2Text
{
  my  ($implType) = @_;
  my  $mapping  = {
                    1 =>  "Relatively addressed in PID",
                    2 =>  "Absolutely addressed in PID",
                  };
  if(defined($mapping->{$implType}))
  {
    return $mapping->{$implType};
  }
  else
  {
    return "unknown";
  }
}



#States for PID alignment
use constant  PID_MERGE_STATE_OCCUPIED        => 1;
use constant  PID_MERGE_STATE_MISSING         => 2;
use constant  PID_MERGE_STATE_UNFILLABLE      => 3;



####################################################################################################
# More complex constants
####################################################################################################
#PrioMap is used to map the priority as string to it's according value.
#The mapping of value to value is also in this hash, this way I can map the priority always,
#independent whether it's a string or a value and will receive it's value
use constant  SIGNALS_PRIOMAP =>  {
                                    LOW     =>  0,  #Map string to value
                                    MEDIUM  =>  1,  #Map string to value
                                    HIGH    =>  2,  #Map string to value
                                    0       =>  0,  #Map value to value
                                    1       =>  1,  #Map value to value
                                    2       =>  2,  #Map value to value
                                  };

#A list of all parameters for the different types of conversion formulae
use constant SIGNALS_LISTOFPARAMETERS =>  {

                                              LINEAR          =>  [
                                                                    'REALFACTOR',
                                                                    'FACTOR',
                                                                    'NORM',
                                                                    'OFFSET',
                                                                  ],
                                              BINARY          =>  [
                                                                    'STARTPOS',
                                                                    'LENGTH',
                                                                  ],
                                              LINEAR_PHYS2INT =>  [
                                                                    'VAL_A',
                                                                    'VAL_B',
                                                                    'VAL_C',
                                                                    'VAL_D',
                                                                  ],
                                          };


####################################################################################################
# Mapping hash for mapping of error number to error message
####################################################################################################
use constant SIGNALS_MAPTEXT   =>
{
  '-1' => "Message was configured absolutely fine",
  '-2' => "Implementation was configured fine",
  '0' => "Different datatypes were given for one message",
  '1' => "No (valid) Signal implementation was found for this message",
  '2' => "A PID and it'S index were configured multiple",
  '3' => "A PID was configured multiple, the signal that was found first, did receive the PID",
  '4' => "The configured external signal number was out of range",
  '5' => "More than one signal was configured with this external signal number",
  '6' => "Datatype for <SIGNALS_ECU_VARIABLE> is missing",
  '7' => "Signal name is missing for the <SIGNALS_ECU_VARIABLE>",
  '8' => "Labelname for <SIGNALS_ECU_VARIABLE> is missing",
  '9' => "Special characters did occur in label name for <SIGNALS_ECU_VARIABLE>",
  '10' => "No signal name was given for <SIGNALS_IMPLEMENT>",
  '11' => "At least one <SIGNALS_STANDARDISATION> is missing it's type value or it's not DIA or CAN",
  '12' => "Output length is missing for <SIGNALS_STANDARDISATION>",
  '13' => "External representation is missing for <SIGNALS_STANDARDISATION>",
  '14' => "Minimum value for external range is missing of invalid",
  '15' => "Maximum value for external range is missing of invalid",
  '16' => "A conversion is missing for <SIGNALS_STANDARDISATION>",
  '17' => "No physical representation is given",
  '18' => "Minimum value is missing or invalid for <SIGNALS_PHYSICAL_REPRESENTATION>",
  '19' => "Maximum value is missing or invalid for <SIGNALS_PHYSICAL_REPRESENTATION>",
  '20' => "No <SIGNALS_STANDARDISATION> at all is configured",
  '21' => "Numerator for a linear conversion is missing",
  '22' => "VALUE_B for the numerator is missing or invalid",
  '23' => "VALUE_C for the numerator is missing or invalid",
  '24' => "Denominator for a linear conversion is missing",
  '25' => "VALUE_E for the denominator is missing or invalid",
  '26' => "VALUE_F for the denominator is missing or invalid",
  '27' => "Different datatypes were given for one message",
  '28' => "No <SIGNALS_ECU_VARIABLE> was given for a signal",
  '29' => "More than one implementation with the same signal name and the same prio found",
  '30' => "More than one <SIGNALS_ECU_VARIABLE> was configured with the same signal name - " .
          "this must be unique!!",
  '40' => "A compu method with this name exists already",
  '41' => "A compu method with this name exists already!",
  '42' => "XML element <SIGNALS_COMPUMETHOD_APPLICABLE> undefined or not given",
  '43' => "A linear physical to internal conversion must NOT be applicable!",
  '44' => "A conversion was given without name!",
  '45' => "No or a wrong datatype was given",
  '46' => "Signal uses a binary conversion that exceeds the possible range of 32Bits",
  '47' => "Signal's Output length is greater than 32",
  #uID error list
  '91' => "This signal was already assigned to another uID beforehand!",
  '92' => "This uID is used more than one time. An uID must be unique. " .
          "The Signal that was configured first with this uID is valid, all other occurences ".
          "of this uID not!",
  '100'=> "Switch Off configuration was invalid. Please check your configuration",
  '101'=> "Priority of Switch Off configuration file was less than HIGH.\nThe Switch Off " .
          "configuration must be done in the master file!!!!",
};

####################################################################################################
# Text mapping for virtual Signals
####################################################################################################
use constant SIGNALS_MAPTEXT_VIRTSIG =>
{
  '0' =>  "A virtual signal with this name exists already",
  '1' =>  "A virtual signal with this name exists already",
  '2' =>  "No function name was given for this virtual signal",
  '3' =>  "No bit length was given for this virtual signal",
  '4' =>  "Signal name doesn't accord to the guidelines -> Name must start with \"Virtual_\"",
  '5' =>  "You have choosen to use unique Identifier for Signals." .
          "This Signal didn't have an uID and was therefore deleted."
};

####################################################################################################
# Text mapping for array Signals
####################################################################################################
use constant SIGNALS_MAPTEXT_ARRSIG =>
{
  '0' =>  "The signal name doesnot comply to ANSI standard",
  '1' =>  "An array signal with this name exists already",
  '2' =>  "No message name was given for this array signal",
  '3' =>  "No length was given for this array signal",
  '4' =>  "Type of the array is not given for this array signal",
  '5' =>  "Datatype of the array is not given for this array signal",
  '6' =>  "The message name doesnot comply to ANSI standard",
  '7' =>  "The name of the array is given in the wrong format.The format should be \"arr_name[index]\"",
  '8' =>  "The number of elements of the array to be read is 0 i.e the tag SIGNALS_ARRAY_LENGTH is zero",
  '9' =>  "The array type is not ARRAY",
  '10'=>  "The datatype of the array is not valid. valid values are uint8,uint16,uint32,sint8,sint16,sint32",
  '11'=>  "Signal name is not given."
      
};

####################################################################################################
# Text mapping for compumethods
####################################################################################################
use constant SIGNALS_MAPTEXT_COMPU =>
{
  'LINEAR_PHYS2INT' =>  "Linear compu method from physical to internal",
  'LINEAR'          =>  "Linear compu method from internal to external",
  'BINARY'          =>  "Binary compu method from internal to external",
  'LINEAR_F'        =>  "Linear compu method from internal to external for float signals"
};
####################################################################################################
# Text mapping for direction of compumethods
####################################################################################################
use constant SIGNALS_MAPTEXT_COMPUDIR  =>
{
  '0' =>  "Physical to internal - is used for calculating linear conversion internal to external",
  '1' =>  "Internal to external - is directly used as a compu method in signals",
  '2' =>  "Internal to external - is directly used as a compu method in signals",
};

####################################################################################################
# Text mapping of TRUE and FALSE to 0 and 1
####################################################################################################
use constant SIGNALS_MAP_TRUE_FALSE  =>
{
      0         =>  'FALSE',
      1         =>  'TRUE',
      'FALSE'   =>  0,
      'TRUE'    =>  1,
};

####################################################################################################
# Text mapping of Yes and No to 0 and 1
####################################################################################################
use constant SIGNALS_MAP_NO_YES  =>
{
      0         =>  'No',
      1         =>  'Yes',
      'No'   =>  0,
      'Yes'    =>  1,
      'no'   =>  0,
      'yes'    =>  1,
      'NO'   =>  0,
      'YES'    =>  1,
};

####################################################################################################
# Hash with std. types and their representations in Signals
####################################################################################################
use constant SIGNALS_MAP_DATATYPES =>
{
  "uint8"   =>  "SIGNALS_UINT8",
  "uint16"  =>  "SIGNALS_UINT16",
  "uint32"  =>  "SIGNALS_UINT32",
  "sint8"   =>  "SIGNALS_SINT8",
  "sint16"  =>  "SIGNALS_SINT16",
  "sint32"  =>  "SIGNALS_SINT32",
  "bool"    =>  "SIGNALS_BOOL",
  "_bit"    =>  "SIGNALS_BIT",
  "real32"  =>  "SIGNALS_REAL32",
  "notvalid"=>  "NOTVALID"
};

####################################################################################################
# Hash with data types supported for array type of signals and their representations in Signals
####################################################################################################
use constant SIGNALS_MAP_ARRAY_DATATYPES =>
{
  "uint8"   =>  "SIGNALS_UINT8",
  "uint16"  =>  "SIGNALS_UINT16",
  "uint32"  =>  "SIGNALS_UINT32",
  "sint8"   =>  "SIGNALS_SINT8",
  "sint16"  =>  "SIGNALS_SINT16",
  "sint32"  =>  "SIGNALS_SINT32",
  "notvalid"=>  "NOTVALID"
};

####################################################################################################
# Hash with datatype limits
####################################################################################################
use constant SIGNALS_DATATYPELIMITS =>
{
  "uint8"   =>  { "MIN" => "0",           "MAX" => "255" },
  "uint16"  =>  { "MIN" => "0",           "MAX" => "65535" },
  "uint32"  =>  { "MIN" => "0",           "MAX" => "4294967295" },
  "sint8"   =>  { "MIN" => "-128",        "MAX" => "127" },
  "sint16"  =>  { "MIN" => "-32768",      "MAX" => "32767" },
  "sint32"  =>  { "MIN" => "-2147483648", "MAX" => "2147483647" },
  "bool"    =>  { "MIN" => "0",           "MAX" => "1" },
  "notvalid"=>  { "MIN" => "0",           "MAX" => "0" },
};


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
#{
    1;
#}

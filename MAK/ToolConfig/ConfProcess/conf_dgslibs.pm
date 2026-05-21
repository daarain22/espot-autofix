package conf_dgslibs;

use strict;
use Exporter;
use conf_process qw ($Pavala_FList_pa);
use conf_process_priv;
use xml_simple;

our @ISA = ("Exporter");
our @EXPORT_OK=qw(GetLongName GetProcessContext);

### Variables for Accessing LongNames
my $pavalaHash_s;
my %LongNameHash_h;
my @Paths_GPavala_a;
my $Flag_ConvertPavala=0;
my $Flag_pavala_access_restricted_s = 0; # Access restricted to DSM module

##############################################################################################
#
# Subroutine  - GetLongName
#
# Description - Returns the LongNames (EN,FR,DE,IT) present in the *.pavala.xml files
#				respective to the input short name.
#				Input  :  A single Short_name
#               Output :  A reference to the LongName hash(DE=>"xyzz",EN=>"abcd"...)
#
#  Supporting Subrouties - ImportPavala(), FetchDataFromPavala() ,PavalaFetchClassAttributes()
#
###############################################################################################

sub GetLongName
{
my $shortName_s=$_[0];
my $PavalaFileList_s=$Pavala_FList_pa;
my @Paths_GPavala_a;
my %reshash_h;
my $flag_s=0;
my $index_s;
my %errorhash_h=("Error","!!LongNames cannnot be retrieved!1. Input ShortName doesn't exist(and/or) 2. *_pavala.xml file does not exist(or empty)");

if(ref $PavalaFileList_s eq "ARRAY" && scalar(@{$PavalaFileList_s})>0)
{
	push(@Paths_GPavala_a,@{$PavalaFileList_s});

}

else
{
	conf_process::Log ("GetLongName Future is not supported");
}

if((!defined $shortName_s) || ($shortName_s eq ""))
{
	return \%errorhash_h;
}


#*********************************************************************************************
#	Creation of Global long name hash will be initiated when GetLongName sub routine
#	called initially. A flag is needed to ensure the creation of longname hash done only once.
#*********************************************************************************************

if($Flag_ConvertPavala==0)
{
	if($#Paths_GPavala_a>=0)
	{
		foreach(@Paths_GPavala_a)
		{
			ImportPavala($_);
		}
	}
	else
	{
		conf_process::Log("# CORE_ENV: Note:  Pavala Filelist is empty!!");
	}
	$Flag_ConvertPavala=1;
}


#*********************************************************************************
#
# Reading the Long names from Longname Hash with reference of Shortname Key
#
#*********************************************************************************


if(($shortName_s ne "") && (scalar(keys(%LongNameHash_h))))
{
	if(exists $LongNameHash_h{$shortName_s})
	{
	my $long_ref_s=\$LongNameHash_h{$shortName_s};

	if(ref $long_ref_s eq "SCALAR")
	{
		$reshash_h{"EN"}=$$long_ref_s;
		$reshash_h{"DE"}=$$long_ref_s;
		$reshash_h{"IT"}=$$long_ref_s;
		$reshash_h{"FR"}=$$long_ref_s;

		$flag_s=1;
	}

	if(ref $$long_ref_s eq "HASH")
	{
		$index_s=$$long_ref_s->{'L-4'};
	}

	if(ref $index_s eq "ARRAY")
	{
	    foreach my $key(@$index_s)
		{
			if($key->{'content'})
			{
				$reshash_h{$key->{'L'}}=$key->{'content'};
			}

			else
			{
				$reshash_h{$key->{'L'}}="";
			}

		}
		$flag_s=1;
	}
	}

	else
	{
		$flag_s=0;
	}

	if($flag_s==1)
	{
	    return (\%reshash_h);
	}
	else
	{
	    return(\%errorhash_h);
	}
}
else
{
	return (\%errorhash_h);
}
}


#################################################################################
#
# Subroutine  - Importpavala
#
# Description - converts the given *.pavala,xml file into a hash which will
#               have the format of "shortname=>LongNames..".
#
# Supporting Subrouties - FetchDataFromPavala() ,FetchClassData(),FetchStructure()
#						  CheckReferenceType()
##################################################################################


sub ImportPavala
{
my $pavalapath_s=$_[0];
my $arr_ref_s;
my @arr_ref_a=();
$xml_simple::PREFERRED_PARSER = 'XML::Parser';
my $xml= xml_simple->new();
	$pavalaHash_s=$xml->XMLin($pavalapath_s);
	if(ref $pavalaHash_s eq "HASH")
	{
		#-----Fetching Contents from <CONF-ITEMS>-----------------------------------------------------------------------------

		if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'CONF-SPEC'}->{'CONF-ITEMS'}->{'CONF-ITEM'})
		{
			$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'CONF-SPEC'}->{'CONF-ITEMS'}->{'CONF-ITEM'};
			FetchDataFromPavala($arr_ref_s);
		}

		# The following conversion is not needed as DSM will use only long names of shortnames
		# which are present under <CONF-ITEMS>

		if($Flag_pavala_access_restricted_s != 0)
		{
			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'};
				FetchDataFromPavala($arr_ref_s);
			}

			#-----Fetching Contents from <SW-FEATURE>-----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-COMPONENT-SPEC'}->{'SW-COMPONENTS'}->{'SW-FEATURE'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-COMPONENT-SPEC'}->{'SW-COMPONENTS'}->{'SW-FEATURE'};
				FetchDataFromPavala($arr_ref_s);
			}


			#-----Fetching Contents from <SW-SYSTEMCONST> -----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-SYSTEMCONSTS'}->{'SW-SYSTEMCONST'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-SYSTEMCONSTS'}->{'SW-SYSTEMCONST'};
				FetchDataFromPavala($arr_ref_s);
			}

			#-----Fetching Contents from <SW-CLASS-INSTANCE> -----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CLASS-INSTANCES'}->{'SW-CLASS-INSTANCE'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CLASS-INSTANCES'}->{'SW-CLASS-INSTANCE'};
				FetchDataFromPavala($arr_ref_s);
			}

			#-----Fetching Contents from <SW-COMPU-METHODS> -----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-COMPU-METHODS'}->{'SW-COMPU-METHOD'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-COMPU-METHODS'}->{'SW-COMPU-METHOD'};
				FetchDataFromPavala($arr_ref_s);
			}

			#-----Fetching Contents from <SW-SERVICE> -----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-SERVICES'}->{'SW-SERVICE'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-SERVICES'}->{'SW-SERVICE'};
				FetchDataFromPavala($arr_ref_s);
			}

			#-----Fetching Contents from <SW-VARIABLE>-----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-VARIABLES'}->{'SW-VARIABLE'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-VARIABLES'}->{'SW-VARIABLE'};

				CheckReferenceType($arr_ref_s,\@arr_ref_a);

					foreach my $temp_s(@arr_ref_a)
					{
						if(exists $temp_s->{'SW-VARIABLES'}->{'SW-VARIABLE'})
						{
							if(($temp_s->{'CATEGORY'} eq "STRUCTURE")||(($temp_s->{'CATEGORY'} eq "UNION")))
							{
								FetchStructure($temp_s);
							}

						}

						else
						{
							FetchDataFromPavala($temp_s);
						}
					}


			}

		#-----Fetching Contents from <SW-CALPRM> -----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CALPRMS'}->{'SW-CALPRM'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CALPRMS'}->{'SW-CALPRM'};

				CheckReferenceType($arr_ref_s,\@arr_ref_a);

					foreach my $temp_s(@arr_ref_a)
					{
						if(exists $temp_s->{'SW-CALPRMS'}->{'SW-CALPRM'})
						{
							if(($temp_s->{'CATEGORY'} eq "STRUCTURE")||(($temp_s->{'CATEGORY'} eq "UNION")))
							{
							FetchStructure($temp_s);
							}
						}

						else
						{
							FetchDataFromPavala($temp_s);
						}
					}
			}


			#-----Fetching Contents from <SW-CLASS> -----------------------------------------------------------------------------

			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CLASSES'}->{'SW-CLASS'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CLASSES'}->{'SW-CLASS'};

				CheckReferenceType($arr_ref_s,\@arr_ref_a);

			  	foreach my $temp_s(@arr_ref_a)
			   	{
			    	FetchClassData($temp_s);
			   	}
	   		}


			if(exists $pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-COMPONENT-SPEC'}->{'SW-COMPONENTS'}->{'SW-CLASS'})
			{
				$arr_ref_s=$pavalaHash_s->{'SW-SYSTEMS'}->{'SW-SYSTEM'}->{'SW-COMPONENT-SPEC'}->{'SW-COMPONENTS'}->{'SW-CLASS'};

				CheckReferenceType($arr_ref_s,\@arr_ref_a);

				foreach my $temp_s(@arr_ref_a)
			   	{
			    	FetchClassData($temp_s);
			   	}
			}
		}

		conf_process::Log("# CORE_ENV: Note: Conversion of *_pavala.xml file Succeeded");
	}
	else
	{
		conf_process::Log("# CORE_ENV: Note: Conversion of *_pavala.xml file is failed because of invalid filecontents.");
	}
}


sub CheckReferenceType
{
	if(ref $_[0] eq "ARRAY")
	{
		@{$_[1]}=@{$_[0]};
	}
	if(ref $_[0] eq "HASH")
	{
		push(@{$_[1]},$_[0]);
	}
}

###################################################################################
#
# Subroutine  - FetchClassData
#
# Description - This subroutine is the supporting subroutine for ImportPavala()
#				for	converting the 'CLASS' elements present in the pavala files
#				into the hash (%LongNameHash_h).
#
####################################################################################

sub FetchClassData
{
	my $ref_s=$_[0];
	my @class_contents_a;
	my $class_s;
	my $category_s=$ref_s->{'CATEGORY'};
	my $classname_s=$ref_s->{'SHORT-NAME'};
	FetchDataFromPavala($ref_s);


	if(($category_s eq "TYPEDEF_SIMPLE") ||($category_s eq "TYPEDEF_STRUCT")||($category_s eq "TYPEDEF_UNION")||($category_s eq "TYPEDEF_ENUM"))
	{
		FetchDataFromPavala($ref_s);
	}

   	if(($category_s eq "STRUCTURE_MODEL") || ($category_s eq "SIMPLE_MODEL") || ($category_s eq "CLASS"))
	{
		if(exists $ref_s->{'SW-CLASS-ATTR'}->{'SW-CALPRM-PROTOTYPES'}->{'SW-CALPRM-PROTOTYPE'} )
		{
		    $class_s=$ref_s->{'SW-CLASS-ATTR'}->{'SW-CALPRM-PROTOTYPES'}->{'SW-CALPRM-PROTOTYPE'} ;
			CheckReferenceType($class_s,\@class_contents_a);
			foreach(@class_contents_a)
			{
				$LongNameHash_h{$classname_s.'.'.$_->{'SHORT-NAME'}}=$_->{'LONG-NAME'};
			}
			@class_contents_a=();
		}
		if(exists $ref_s->{'SW-CLASS-ATTR'}->{'SW-CLASS-PROTOTYPES'}->{'SW-CLASS-PROTOTYPE'} )
		{
			 $class_s=$ref_s->{'SW-CLASS-ATTR'}->{'SW-CLASS-PROTOTYPES'}->{'SW-CLASS-PROTOTYPE'} ;

			CheckReferenceType($class_s,\@class_contents_a);

			foreach(@class_contents_a)
			{
				$LongNameHash_h{$classname_s.'.'.$_->{'SHORT-NAME'}}=$_->{'LONG-NAME'};
			}
			@class_contents_a=();
		}
		if(exists $ref_s->{'SW-CLASS-ATTR'}->{'SW-VARIABLE-PROTOTYPES'}->{'SW-VARIABLE-PROTOTYPE'} )
		{
			$class_s=$ref_s->{'SW-CLASS-ATTR'}->{'SW-VARIABLE-PROTOTYPES'}->{'SW-VARIABLE-PROTOTYPE'} ;

			CheckReferenceType($class_s,\@class_contents_a);

			foreach(@class_contents_a)
			{
				$LongNameHash_h{$classname_s.'.'.$_->{'SHORT-NAME'}}=$_->{'LONG-NAME'};
			}
			@class_contents_a=();
		}

		if(exists $ref_s->{'SW-CLASS-ATTR'}->{'SW-SERVICE-PROTOTYPES'}->{'SW-SERVICE-PROTOTYPE'} )
		{
			$class_s=$ref_s->{'SW-CLASS-ATTR'}->{'SW-SERVICE-PROTOTYPES'}->{'SW-SERVICE-PROTOTYPE'} ;

			CheckReferenceType($class_s,\@class_contents_a);

			foreach(@class_contents_a)
			{
				$LongNameHash_h{$classname_s.'.'.$_->{'SHORT-NAME'}}=$_->{'LONG-NAME'};
			}
			@class_contents_a=();
		}

		if($ref_s->{'SW-CLASS-ATTR-IMPLS'}->{'SW-CLASS-ATTR-IMPL'})
		{
			$class_s=$ref_s->{'SW-CLASS-ATTR-IMPLS'}->{'SW-CLASS-ATTR-IMPL'};
			CheckReferenceType($class_s,\@class_contents_a);

			foreach(@class_contents_a)
			{
				$LongNameHash_h{$classname_s.'.'.$_->{'SHORT-NAME'}}=$_->{'LONG-NAME'};
			}
			@class_contents_a=();
		}

	}
 }

###################################################################################
#
# Subroutine  - FetchStructure
#
# Description - This subroutine is the supporting subroutine for ImportPavala()
#				for	converting the 'STRUCTURE' or 'UNION' categoried elements
#				present in the pavala files	into the hash (%LongNameHash_h)
#
####################################################################################


sub FetchStructure
{
	my $ref_s=$_[0];
	my $short_struct_s=$ref_s->{'SHORT-NAME'};
	my $category_s=$ref_s->{'CATEGORY'};
	my $arr_ref_s;

	$LongNameHash_h{$short_struct_s}=$ref_s->{'LONG-NAME'};

	if(exists $ref_s->{'SW-VARIABLES'}->{'SW-VARIABLE'})
	{
		my @structure_elements_a;
		$arr_ref_s=$ref_s->{'SW-VARIABLES'}->{'SW-VARIABLE'};
		CheckReferenceType($arr_ref_s,\@structure_elements_a);
		foreach(@structure_elements_a)
		{
		$LongNameHash_h{$short_struct_s.'.'.$_->{'SHORT-NAME'}}=$_->{'LONG-NAME'};
		}

	}
	if(exists $ref_s->{'SW-CALPRMS'}->{'SW-CALPRM'})
	{
		my @structure_elements_a=();
		$arr_ref_s=$ref_s->{'SW-CALPRMS'}->{'SW-CALPRM'};
		CheckReferenceType($arr_ref_s,\@structure_elements_a);

		foreach(@structure_elements_a)
		{
		$LongNameHash_h{$short_struct_s.'.'.$_->{'SHORT-NAME'}}=$_->{'LONG-NAME'};
		}
	}
  }


###################################################################################
#
# Subroutine  - FetchDataFromPavala
#
# Description - This subroutine is the supporting subroutine for ImportPavala()
#				for fetching and storing the (shortname,Longnames) pair into the
#				%LongNameHash_h
#
####################################################################################

sub FetchDataFromPavala
{
	my $ref_s=$_[0];
	my @pavala_elements_a;

	if(ref $ref_s eq "ARRAY")
	{
		@pavala_elements_a=@{$ref_s};
	}
	else
	{
		push(@pavala_elements_a,$ref_s);
	}

	foreach my $temp_s(@pavala_elements_a)
	{
		if(exists $LongNameHash_h{$temp_s->{'SHORT-NAME'}})
		{
			if(ref $LongNameHash_h{$temp_s->{'SHORT-NAME'}} eq "HASH")
			{
			if(! defined($LongNameHash_h{$temp_s->{'SHORT-NAME'}}->{'L-4'}[0]->{'content'})
			   &&!defined($LongNameHash_h{$temp_s->{'SHORT-NAME'}}->{'L-4'}[1]->{'content'})
			   && !defined($LongNameHash_h{$temp_s->{'SHORT-NAME'}}->{'L-4'}[2]->{'content'})
			   && !defined($LongNameHash_h{$temp_s->{'SHORT-NAME'}}->{'L-4'}[3]->{'content'}))
			{
				$LongNameHash_h{$temp_s->{'SHORT-NAME'}}=$temp_s->{'LONG-NAME'};
			}
			else
			{
				next;
				}
			}
		}

		else
		{
			if(exists $temp_s->{'LONG-NAME'})
			{
				$LongNameHash_h{$temp_s->{'SHORT-NAME'}}=$temp_s->{'LONG-NAME'};
			}
			else
			{
				$LongNameHash_h{$temp_s->{'SHORT-NAME'}}='';
			}
		}

	}
}

#---------------------------------------------------------------------------------------------------
#
# GetProcessContext
#
# This routine returns current context of confprocess.
# For Example "MDG1" for MDG1 build environment and "MEDC17" for MEDC17 build environment.
#
#---------------------------------------------------------------------------------------------------
sub GetProcessContext
{
return "MDG1";
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
1;
}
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
package epmdb;
use strict;
use warnings;
use Data::Dumper;

my  $self = undef;


sub New
{
  my  ($ref)  = @_;
  my  $class = ref($ref) || $ref;

  #Do create a new object only in case it hasn't been done yet. This ensures that all callers work
  #on the same object data.
  if(!defined($self))
  {
    $self =
    {
      #Pointers for sub module storage
      checkrules  =>  {},
      submodules  =>  {},
      codegen     =>  {},
      sysconst    =>  {},
      errhdlr     =>  epmsrv_error->New(),
      requests    =>  {},
      reports     =>  {},
      restrictions=>  epmdb_restrict->New(),
      osisr       =>  {},
    };
  }

  bless $self, $class;
  return $self;
}

sub StoreOsIsrContainer
{
  my  ($self, $osIsr) = @_;
  $self->{osisr}{$osIsr->GetID()} = $osIsr;
}

sub GetListOsIsrContainer
{
    my  ($self) = @_;
    return sort(keys(%{$self->{osisr}}));
}

sub GetOsIsrContainer
{
    my  ($self, $name)  = @_;
    if(defined($self->{osisr}{$name}))
    {
        return $self->{osisr}{$name};
    }
    else
    {
        return undef;
    }
}

sub StoreReport
{
  my  ($self, $modName, $report)  = @_;
  $self->{reports}{$modName} = $report;
}

sub GetReport
{
  my  ($self, $modName) = @_;
  if(defined($self->{reports}{$modName}))
  {
    return $self->{reports}{$modName};
  }
  else
  {
    return undef;
  }

}
sub Request
{
  my  ($self, $nameReq, $descReq) = @_;
  $descReq = "" if(!defined($descReq));
  if(!defined($self->{requests}{$nameReq}))
  {
    $self->{requests}{$nameReq} = RequestingValues->New(longname => $descReq, name => $nameReq);
  }
  return $self->{requests}{$nameReq};
}

sub RequestList
{
  my  ($self) = @_;
  return sort(keys(%{$self->{requests}}));
}
sub StoreErrHdlr
{
  my  ($self, $ptErr) = @_;
  $self->{errhdlr} = $ptErr;
}

sub GetErrHdlr
{
  my  ($self) = @_;
  return $self->{errhdlr};
}

sub GetSysConst
{
  my  ($self) = @_;
  if(defined($self->{sysconst}))
  {
    return $self->{sysconst};
  }
  else
  {
    return undef;
  }
}

sub StoreCodeGen
{
  my  ($self, $ptCodeGen) = @_;
  $self->{codegen} = $ptCodeGen;
}

sub GetCodeGen
{
  my  ($self) = @_;
  if(defined($self->{codegen}))
  {
    return $self->{codegen};
  }
  else
  {
    return undef;
  }
}

sub SetStoragePath
{
  my  ($self, $module, $path) =  @_;
  $self->{paths}{$module} = $path;
}

sub GetStoragePath
{
  my  ($self, $module) =  @_;
  if(defined($self->{paths}{$module}))
  {
    return $self->{paths}{$module};
  }
  else
  {
    return undef;
  }
}

sub StoreSubModule
{
  my  ($self, $modName, $module) = @_;
  if(!defined($self->{submodules}{$modName}))
  {
    $self->{submodules}{$modName} = $module;
    return 1;
  }
  else
  {
    return 0;
  }
}
sub GetSubModule
{
  my  ($self, $modName) = @_;
  if(defined($self->{submodules}{$modName}))
  {
    return $self->{submodules}{$modName};
  }
  else
  {
    return undef;
  }
}

sub StoreRule
{
  my  ($self, $package, $ptRule)  = @_;
  $self->{checkrules}{$package} = $ptRule;
}

sub GetRule
{
  my  ($self, $package)  = @_;
  if(defined($self->{checkrules}{$package}))
  {
    return $self->{checkrules}{$package};
  }
  else
  {
    return undef;
  }
}

sub GetRestriction
{
    my  ($self) = @_;
    return $self->{restrictions};
}


package RequestingValues;
use strict;
use warnings;
use Data::Dumper;
our @ISA=qw(epmdb_base);

sub New
{
  my  ($ref, %par)  = @_;
  my  $class = ref($ref) || $ref;
  my  $self =
  {
    longname  =>  $par{longname},
    name  =>  $par{name},
    data  =>  {},
    min   =>  undef,
    max   =>  undef,
  };

  bless $self, $class;
  return $self;
}

sub ListData
{
  my  ($self) = @_;
  return (sort(keys(%{$self->{data}})));
}
sub Data
{
  my  ($self, $data)  = @_;
  return $self->{data}{$data};
}
sub Add
{
  my  ($self, $val, $requester) = @_;
  if(!defined($self->{data}{$val}))
  {
    $self->{data}{$val} =
    {
      value     =>  $val,
      requester =>  $requester,
    };
    if(!defined($self->{min}) or $self->{min}{value} > $val)
    {
      $self->{min} = $self->{data}{$val};
    }
    if(!defined($self->{max}) or $self->{max}{value} < $val)
    {
      $self->{max} = $self->{data}{$val};
    }
  }
  else
  {
    $self->{data}{$val}{requester} .= "," . $requester;
  }
}

sub Get
{
  my  ($self, $type)  = @_;
  if(defined($self->{$type}))
  {
    return $self->{$type}{value};
  }
  else
  {
    return undef;
  }
}

sub Requester
{
  my  ($self, $type)  = @_;
  if(defined($self->{$type}))
  {
    return $self->{$type}{requester};
  }
  else
  {
    return undef;
  }
}



package epmdb_sysconst;
use strict;
use warnings;
use Data::Dumper;
our @ISA=qw(epmdb_base);

sub New
{
  my  ($ref, $ptConfData, $ptErrorHdl, $ptReqSysConst)  =  @_;
  my $class    = ref($ref) || $ref;

  my  $self =
  {
    bad   =>  [],	#Store all faulty system constants in a simple array as they will be reported as a list only, no keyed access required.
    good  =>  {},	#Store all correct system constants in a hash as keyed access is required for easier usage later on
  };

  bless $self, $class;
  $self->CreateList($ptConfData->{Epm_Config}{EPMPROT_SYSCONSTS}, $ptErrorHdl);
  foreach my $reqSysConst (@$ptReqSysConst)
  {
  	if(!($self->Exists($reqSysConst)))
  	{
  		$ptErrorHdl->AddError
  		(
  			{
  				SHORTNAME	=>	"EPMPROT_SYSCONST",
  				LONGNAME	=>	"Systemconstant " . $reqSysConst,
  				VALUE		=>	"None",
  				MESSAGE		=>	"System constant " . $reqSysConst  ." must be present and configured in project but is missing.\n" .
  								"Please check and correct.",
  				FILEREF		=>	"File name cannot be given as value is missing",
  			}
  		);
  	}
  }
  return $self;
}

sub CreateList
{
  my  ($self, $ptConfData, $ptErrorHdl)  = @_;
  foreach my $sysConst (@{$ptConfData->{EPMPROT_SYSCONST}})
  {
    $self->Add(systemconstant->New($sysConst), $ptErrorHdl);
  }
}

sub Add
{
  my  ($self, $sysConst, $ptErrorHdl)  = @_;
  my  $retVal = 0;

  if($sysConst->Valid())
  {
    if(!defined($self->{good}{$sysConst->Name()}))
    {
      $self->{good}{$sysConst->Name()} = $sysConst;
      $retVal = 1;
      if(systemconstant_compumethod::CM_Exists($sysConst->Name()))
      {
        $self->{good}{$sysConst->Name()}{hascompu} = 1;
      }
      else
      {
        $self->{good}{$sysConst->Name()}{hascompu} = 0;
      }
    }
    else
    {
      $ptErrorHdl->AddError();
    }
  }
  else
  {
    #Invalid system constant, add it to the "bad" list
    push @{$self->{bad}}, $sysConst
  }
  return $retVal;
}

sub Exists
{
  my  ($self, $sysConstName)  = @_;
  if(defined($self->{good}{$sysConstName}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

sub Get
{
  my  ($self, $sysConstName)  = @_;
  if(defined($self->{good}{$sysConstName}))
  {
    $self->{good}{$sysConstName};
  }
  else
  {
    return undef;
  }
}

sub GetValue
{
  my  ($self, $sysConstName, $verbal)  = @_;

  $verbal = "int" if(!defined($verbal));

  if(defined($self->{good}{$sysConstName}))
  {
    if($verbal eq "phys" and $self->{good}{$sysConstName}{hascompu} == 1)
    {
      #Physical value has been chosen and compumethod exists. Try to convert
      my  $result = systemconstant_compumethod::Convert($sysConstName, $self->{good}{$sysConstName}->Value());
      if(defined($result))
      {
        return $result;
      }
      else
      {
        $self->{good}{$sysConstName}->Value();
      }
    }
    else
    {
      $self->{good}{$sysConstName}->Value();
    }
  }
  else
  {
    return undef;
  }
}

sub GetNames
{
  return sort(keys(%{$_[0]->{good}}));
}




sub GetReport
{
  my  ($self) = @_;
  my  $chapter =
  {
    type    => "CHAPTER",
    id      => "sysconst",
    title   => "List of system constants",
    content =>
    [
      {
        type      =>  "PARA",
        id        =>  "sysconstdesc",
        linebreak =>  1,
        width     =>  100,
        content   =>  "Find below a list of all system constants that were imported in the protected ".
                      "configuration part of Epm to configure certain settings",
      }
    ],
  };

  my  $table  =
  {
    title     =>  "",
    id        =>  "tableSysConst",
    type      =>  "TABLE",
    border    =>  1,
    colwidths =>  [30, 10, 60],
    header    =>  ["SysConst name", "Value", "File reference"],
    content   =>  [],
  };

  foreach my $scName ($self->GetNames())
  {
    my  $sc = $self->Get($scName);
    push @{$table->{content}},
    [
      $sc->Name(),
      $sc->Value(),
      $sc->File(),
    ];
  }
  push @{$chapter->{content}}, $table;
  return $chapter;
}

package systemconstant;
use strict;
use warnings;
use Data::Dumper;
our @ISA=qw(epmdb_base);

sub New
{
  my  ($ref, $ptConfData)  =  @_;
  my  $class = ref($ref) || $ref;
  my  $bIsValid = 1;
  my  $errMess  = "";

  my  $self =
  {
    name    =>  $ptConfData->{EPMPROT_SYSCONSTNAME}{content},
    value   =>  $ptConfData->{EPMPROT_SYSCONSTVALUE}{content},
    fileref =>  $ptConfData->{FileRef},
  };

  foreach my $key (keys(%$self))
  {
    unless($key eq "file")
    {
      if(!defined($self->{$key}))
      {
        $errMess .= $key . " for systemconstant in file " . $ptConfData-> {FileRef} . " is missing.\n";
        $bIsValid = 0;
      }
      elsif($self->{$key} eq "")
      {
        $errMess  .= $key . " for systemconstant in file " . $ptConfData-> {FileRef} . " is empty.\n";
        $bIsValid = 0;
      }
    }
  }
  $self->{isvalid} = $bIsValid;
  $self->{error} = $errMess;

  bless $self, $class;
  return $self;
}

sub GetError{return $_[0]->{error};}



package systemconstant_compumethod;
#List of all known compumethods
my  %lstCompuMethods =
(
  CRS_BACKUP_CASTYP_SY  =>
  {
    0 => "ZN_PLUS_1_WHEEL",
    1 => "DS_STD_WHEEL",
    2 => "GS_STD_WHEEL",
    3 => "HALFMOON_WHEEL",
    7 => "CAS_3TOOTH_180_60",
  },
  CRS_CY30CONF_SY =>
  {
    0 =>  "HARD_WIRED - Pin CONF_TH and Pin CONF_K of CY30 are hard-wired",
    1 =>  "CONF_TH_VIA_SW - Pin CONF_TH is set from software, pin CONF_K is hard wired",
    2 =>  "CONF_K_VIA_SW - Pin CONF_TH is hard wired, pin CONF_K is set from software",
    3 =>  "CONF_TH_K_VIA_SW - Both pins CONF_TH and CONF_K of are set from software",



  },
);

sub CM_Exists
{
  my  ($sysConstName) = @_;
  return 1 if(defined($lstCompuMethods{$sysConstName}));
  return 0;
}

sub Convert
{
  my  ($sysConstName, $value) = @_;
  if(CM_Exists($sysConstName))
  {
    if(defined($lstCompuMethods{$sysConstName}{$value}))
    {
    return $lstCompuMethods{$sysConstName}{$value};
    }
    else
    {
      return undef;
    }
  }
  else
  {
    return undef;
  }
}

package epmdb_restrict;
use strict;
use warnings;
use Data::Dumper;

sub New
{
  my  ($ref)  = @_;
  my  $class = ref($ref) || $ref;
  my  $self =
  {
    data  =>  {},
  };
  bless $self, $class;
  return $self;
}

sub Add
{
  my  ($self, $id, $val, $mod, $file)  =  @_;
  if(!defined($self->{data}{$id}))
  {
      $self->{data}{$id} =
      {
          value   =>  $val,
          module  =>  $mod,
          fileref =>  $file,
      };
      return 1;
  }
  else
  {
      return 0;
  }
}

sub Exists
{
	my	($self, $id)	=	@_;
	if(defined($self->{data}{$id}))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}
sub GetData
{
    my  ($self, $id, $key)  = @_;
    if(defined($self->{data}{$id}))
    {
        return $self->{data}{$id}{$key};
    }
    else
    {
      return undef;
    }
}

sub GetValue{return $_[0]->GetData($_[1], "value");}
sub GetModule{return $_[0]->GetData($_[1], "module") || "Unknown module";}
sub GetFile{return $_[0]->GetData($_[1], "fileref") || "Unknown configuration file";}


####################################################################################################
# package epmdb_base
#   Base package for handling access to all common object properties like name, value, ...
####################################################################################################
package epmdb_base;

sub Name{return $_[0]->{name};}
sub LongName{return $_[0]->{longname};}
sub Value{return $_[0]->{value};}
sub Valid{return $_[0]->{isvalid};}
sub File{return $_[0]->{fileref};}
sub Content{return $_[0]->{$_[1]}->{content};}

####################################################################################################
# GetListAutoFiles
#   Return a list of all auto files to be generated
# parameters: 0: Pointer to object storing the file list
#             1: Category of auto file
#   Returns an array containing all auto files to be generated
#   If the category is not supported, an empty array will be returned.
####################################################################################################
sub GetListAutoFiles
{
  my  ($self, $cat) = @_;
  return @{$self->{files}{$cat}} if(defined($cat) and defined($self->{files}{$cat}));
  return ();
}

1;

1;

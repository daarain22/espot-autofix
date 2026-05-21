package signals_std_conf_repgen_convert;
use strict;
use warnings;
use Data::Dumper;

my  $ConvertFuncs =
{
  PARA    =>  \&ConvertPara,
  CHAPTER =>  \&ConvertChapter,
  TABLE   =>  \&ConvertTable,
  LIST    =>  \&ConvertList,
};

####################################################################################################
# Converts from the old DiagInf Report Generator format to the new Conf Report Generator format
####################################################################################################
sub ConvertReport
{
  my  ($repOld) = @_;
  my  $repNew = {};

  $repNew =
  {
    admindata =>  {
                    compname  =>  $repOld->{module},
                    version   =>  '',
                    support   =>  {
                                    name        =>  '',
                                    mail        =>  '',
                                    phone       =>  '',
                                    department  =>  '',
                                  },
                  },
    contents  =>  [],
    settings  =>
    {
      formattype  =>  "text",
    }
  };
  print STDOUT Dumper($repOld) . "\n";
  foreach my $content ($repOld->{chapters})
  {
      push @{$repNew->{contents}}, &{$ConvertFuncs->{CHAPTER}}($content);
  }
  return $repNew;
}

sub ConvertTable
{
  my  ($tableOld) = @_;
  my  $width = 0;
  my  @widths = ();

  map{$width += $_} @{$tableOld->{colwidths}};
  foreach  (@{$tableOld->{colwidths}})
  {
    push @widths, ($_/$width*100) . "%";
  }

  my  $tableNew =
  {
    type      =>  'TABLE',
    border    =>  $tableOld->{border},
    colwidths =>  \@widths,
    contents  =>  [],
  };
  if(defined($tableOld->{header}))
  {
    my  $rowHead  =
    {
      type    =>  "TR",
      contents=>  [],
    };
    foreach my $th (@{$tableOld->{header}})
    {
      push @{$rowHead->{contents}},
      {
        type    =>  "TH",
        text_en =>  $th,
      };
    }
    push @{$tableNew->{contents}}, $rowHead;
  }

  foreach my $rowOld (@{$tableOld->{content}})
  {
    my  $rowNew =
    {
      type      =>  "TR",
      contents  =>  [],
    };
    foreach my $colOld (@{$rowOld})
    {
      push @{$rowNew->{contents}},
      {
        type    =>  "TD",
        text_en =>  $colOld,
      };
    }
    push @{$tableNew->{contents}}, $rowNew;
  }
  return $tableNew;
}

sub ConvertChapter
{
  my  ($chapterOld) = @_;
  my  $chapterNew =
  {
    type        =>  "CHAPTER",
    caption_en  =>  $chapterOld->{title},
    id          =>  $chapterOld->{id},
    contents    =>  [],
  };
  foreach my $content (@{$chapterOld->{content}})
  {
      push @{$chapterNew->{contents}}, &{$ConvertFuncs->{$content->{type}}}($content);
  }
  return $chapterNew;
}
sub ConvertList
{
  my  ($listOld)  = @_;
  my  $listNew  =
  {
    type    =>  "LIST",
    subtype =>  $listOld->{listtype},
    contents=>  [],
  };
  foreach my $item (@{$listOld->{content}})
  {
    push @{$listNew->{contents}},
    {
      type      =>  "ITEM",
      contents  =>
      [
        {
          type    =>  "P",
          text_en =>  $item
        }
      ],
    };
  }
  return $listNew;
}
sub ConvertPara
{
  my  ($paraOld)  = @_;
  my  $paraNew  =
  {
    type    =>  "P",
    text_en =>  $paraOld->{content},
  };

  return $paraNew;
}


1;

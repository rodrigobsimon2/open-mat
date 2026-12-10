# pacx.pl PAC OUTDIR: write every entry of a .pac (16 B header + 32 B entries), inflating YZLI leaves
use Compress::Zlib; my ($f,$out)=@ARGV; open(my $h,'<:raw',$f) or die; local $/; my $d=<$h>;
my $n=unpack('N',$d);
for my $i (0..$n-1){ my $e=substr($d,16+$i*32,32); my ($name,$ext,$size,$off)=unpack('Z16 Z4 N N',$e);
  my $b=substr($d,$off,$size); if(substr($b,0,4) eq 'YZLI'){ my ($z)=inflateInit(); my $c=substr($d,$off+16); ($b)=$z->inflate($c); }
  open(my $o,'>:raw',"$out/$name.$ext") or die; print $o $b; close $o; }
print "$n entries\n";

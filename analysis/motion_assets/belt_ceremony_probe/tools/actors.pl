# actors.pl DIR: per cutscene group (eNNN), the actor records found in its .pms entries:
# 16 bytes {u8 kind, u8 slot, u8 ?, 0xff, u16 0|1, u16 0, u24 motion set, u8 variant, u32 flags}
my %g; for my $f (glob("$ARGV[0]/e*.pms")){ my ($grp)=$f=~/(e\d+)_/; open(F,'<:raw',$f); local $/; my $d=<F>;
  while($d=~/(.)(.)(.)\xff\x00([\x00\x01])\x00\x00\x00(..)(.)(....)/sg){ my ($k,$m,$v,$fl)=(ord($1),unpack('n',$5),ord($6),unpack('N',$7)); next if $k>0x20||$m<6000||$m>9000;
    $g{$grp}{sprintf("k%02x m%d f%08x",$k,$m,$fl)}++; pos($d)-=0; } }
for my $grp (sort {substr($a,1)<=>substr($b,1)} keys %g){ print "$grp: ",join(", ",map{"$_ x$g{$grp}{$_}"} sort keys %{$g{$grp}}),"\n"; }

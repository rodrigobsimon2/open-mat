# pmflw.pl FILE [full]: list the flows of sys/pmflw (PFLW): header u16 id,u16 steps; 64-byte steps
open(F,"<:raw",$ARGV[0]);local $/;$d=<F>;($n)=unpack("N",substr($d,8,4));@o=(0,unpack("N".($n-1),substr($d,16,4*($n-1))));
for $i(0..$n-1){$p=0xb0+$o[$i]; ($id,$c)=unpack("n2",substr($d,$p,4)); printf "flow %2d @0x%04x steps=%d:",$id,$p,$c;
 for $s(0..$c-1){ $r=substr($d,$p+4+$s*64,64); @w=unpack("n6 N3 N8 N2",$r);
  if($ARGV[1]){ printf "\n  ev%-5d slot=%-3d c=%04x d=%04x e=%04x | %08x | %s | %08x %08x",$w[0],$w[1],@w[3..5],$w[6],join(" ",map{sprintf "%x",$_}@w[9..16]),@w[17..18]; }
  else { printf " %s",($w[0]==65535?"END$w[4]":"$w[0]/$w[1]"); } } print "\n"; }

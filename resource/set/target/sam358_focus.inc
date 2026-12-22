{selector {type "sam358_focus"}
 {group
  {ignore {not class medium_UAV_kamikaze} {not class medium_UAV} {not class airborne} {not class Helicopter} {not class small_UAV}}
  {ignore {entity sam358_irn_air}}
  {sort {entity hero120} distance}
  {sort {entity aras3_rezvan_irn_air} distance}
  {sort {entity harpy_prr} distance}
  {sort distance}
 }
}
{selector {type "sam358_seeker"}
 {group
  {ignore {not class medium_UAV_kamikaze} {not class medium_UAV} {not class airborne} {not class Helicopter} {not class small_UAV}}
  {ignore {entity sam358_irn_air}}
 }
}

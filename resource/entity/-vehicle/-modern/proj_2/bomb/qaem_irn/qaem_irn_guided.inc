(include "/properties/projectile_impulse.ext")
{extender "stuff" {item "qaem_irn_impactor"}}
{props "qaem_irn_guided"}
("impulse_engine" missile("qaem_irn")
    fore_offset(18) cont_offset(-50)
    calibre(125) length(1264)
)
("impulse_glide_bomb")
("guidance_double" country(irn) type(gps) typeaj(gps) guidance(qaem_irn) guidanceaj(qaem_irn_aj))
("impulse_missile_armor" thickness(3) durability(20))

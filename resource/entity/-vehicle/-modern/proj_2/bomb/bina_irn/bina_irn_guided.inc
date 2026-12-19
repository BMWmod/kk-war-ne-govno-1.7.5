(include "/properties/projectile_impulse.ext")
{extender "stuff" {item "bina_irn_impactor"}}
{props "bina_irn_guided"}
("impulse_engine" missile("bina_irn")
    fore_offset(31) cont_offset(-70)
    calibre(275) length(3050)
)
("impulse_glide_bomb")
("guidance_double" country(irn) type(gps) typeaj(gps) guidance(yasin_irn) guidanceaj(yasin_irn_aj))
("impulse_missile_armor" thickness(3) durability(20))
{volume "body" {Thickness 3}}
{volume "ground" {Thickness 3}}

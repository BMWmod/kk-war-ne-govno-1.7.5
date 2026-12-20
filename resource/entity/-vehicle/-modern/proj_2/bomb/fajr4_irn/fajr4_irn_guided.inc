(include "/properties/projectile_impulse.ext")
{extender "stuff" {item "fajr4_irn_impactor"}}
{props "fajr4_irn_guided"}
("impulse_engine" missile("fajr4_irn")
    fore_offset(49) cont_offset(-102)
    calibre(320) length(4900)
)
("impulse_glide_bomb")
("guidance_double" country(irn) type(gps) typeaj(gps) guidance(yasin_irn) guidanceaj(yasin_irn_aj))
("impulse_missile_armor" thickness(3) durability(20))
{volume "body" {Thickness 3}}
{volume "ground" {Thickness 3}}

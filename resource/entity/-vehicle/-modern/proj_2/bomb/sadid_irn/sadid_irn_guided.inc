(include "/properties/projectile_impulse.ext")
{props "sadid_irn_guided"}
("impulse_engine" missile("sadid_irn")
    fore_offset(18) cont_offset(-50)
    calibre(149) length(1432)
)
("impulse_glide_bomb")
("guidance_double" country(irn) type(gps) typeaj(gps) guidance(sadid_irn) guidanceaj(sadid_irn_aj))
("impulse_missile_armor" thickness(3) durability(20))

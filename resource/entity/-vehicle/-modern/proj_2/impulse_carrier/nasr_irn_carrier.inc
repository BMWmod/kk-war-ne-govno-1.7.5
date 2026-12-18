(include "/properties/projectile_impulse.ext")
    {props "nasr_irn_flight"}
    {extender "stuff"
        {item "nasr_irn_impactor"}
    }
    ("impulse_engine" missile("nasr_irn")
    fore_offset(33) cont_offset(-70)
    calibre(300) length(3300)
    )

    ("impulse_cruise_missile" bone(missile_point))
    ("guidance_double" country(irn) type(gps) typeaj(gps) guidance(yasin_irn) guidanceaj(yasin_irn_aj))
    ("impulse_allow_manual_control")
    ("impulse_missile_armor" thickness(3) durability(30))
    {props "ecm_vulnerable_rus"}

; Uncrewed ground vehicle. Only an attack order or the loss of the unit consumes the charge.
{
    "nso_ratel"
    {on fire "gun"
        {delay 0.1 {call "explosion"}}
    }
    {on "ratel_once"
        {if not "ratel_used"
            {set "ratel_used" 1}
            {stuff_detonate}
        }
    }
    {on "mp_destroy" overload
        {call "explosion"}
    }
    {on "_explosion" overload
        {call "ratel_once"}
        {inherited}
    }
    {on "_burnout" overload
        {call "ratel_once"}
        {inherited}
    }
}

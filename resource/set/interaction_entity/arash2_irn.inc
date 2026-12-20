{
    "arash2_irn" ("man_kat_sound")
    {on fire "gun2" overload
        (define "arash_fire"
            name "%0"
            {spawn "arash2_irn_air" "launch%0" x}
            {spawn "startsmoke" "shooter%0" x}
        )
        {if ("arash_fire" args 00) else ("arash_fire" args 01) else ("arash_fire" args 02) else ("arash_fire" args 03) else ("arash_fire" args 04)}
    }
}

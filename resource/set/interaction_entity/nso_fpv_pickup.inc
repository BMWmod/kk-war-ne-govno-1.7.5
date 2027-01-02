; /map/nso_fpv_pickup.inc checks each pickup against the player's free
; manned FPV stations. The aircraft is the stock fpv_drone, so assignment,
; range, channel release and loss of signal stay in fpv_operators.inc.
{"nso_fpv_pickup"
    ; As on Arash-2, gun2 is independent of the car's update_gun.
    ; Leave the crew and manual control alone. End just this fire order.
    {on fire "gun2" overload
        {if name "00" {tags add "nso_fpv_slot00"}
         else name "01" {tags add "nso_fpv_slot01"}
         else name "02" {tags add "nso_fpv_slot02"}
         else {tags add "nso_fpv_slot03"}}
        {tags add "nso_fpv_pending"}
        {tags remove "nso_fpv_seen"}
        {drop_orders}
        {weapon_work "gun2" 0}
    }
    {on "nso_fpv_clear"
        {tags remove "nso_fpv_pending"}
        {tags remove "nso_fpv_slot00"}
        {tags remove "nso_fpv_slot01"}
        {tags remove "nso_fpv_slot02"}
        {tags remove "nso_fpv_slot03"}
    }
    {on "nso_fpv_open"
        {if tagged "nso_fpv_pending"
            {if tagged "nso_fpv_slot00" {spawn "fpv_drone" "launch00" x}
             else tagged "nso_fpv_slot01" {spawn "fpv_drone" "launch01" x}
             else tagged "nso_fpv_slot02" {spawn "fpv_drone" "launch02" x}
             else tagged "nso_fpv_slot03" {spawn "fpv_drone" "launch03" x}}
            {call "nso_fpv_clear"}
        else
            ; A station may have appeared while the crew were boarding.
            ; Recheck on each grant, including after repair or a crew swap.
            {if not work "body" {weapon_work "gun2" 0}
             else not work "turret" {weapon_work "gun2" 0}
             else not work "gun2" {weapon_work "gun2" 0}
             else tagged "contusion" {weapon_work "gun2" 0}
             else {weapon_work "gun2" 1}}
        }
    }
    {on "nso_fpv_closed"
        ; On race failure the map has already put the round back in the box.
        {if tagged "nso_fpv_pending" {call "nso_fpv_clear"}}
        {weapon_work "gun2" 0}
    }
}

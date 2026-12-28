;What the Sting attacks by itself: drones of every kind, also the jet Geran-5. Helicopters, planes and FPV drones only on an order
{selector {type "sting_focus"}
	{group
		{ignore {not class medium_UAV_kamikaze} {not class medium_UAV} {not class small_UAV} {not class small_UAV_kamikaze} {not class geran5_uav}}
		{ignore {entity sting_ukr}}
		{sort distance}
	}
}

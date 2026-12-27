MaxSquadSize = 6
OrderRotationPeriod = 120000 -- 2 min; 1000 tic == 1 sec
FlagPriority = {Captured = 1, Enemy = 3, Neutral = 2}
SpecialPoints = 10

-- Work it harder, make it better!

UnitClass = {
	Infantry = "Infantry",
	Vehicle = "Vehicle",
	Tank = "Tank",
	ATTank = "ATTank",
	ATInfantry = "ATInfantry",
	HeavyTank = "HeavyTank",
	Hero = "Hero"
}


function readAllUnits(sq,units,army)
	local mod_folder_name = "kk-war-ne-govno-1.7.5"				-- Mod folder name here.

	local path = "mods\\"..mod_folder_name.."\\resource\\set\\multiplayer\\units\\"	-- Path to units folder. Example: "mods\\"..mod_folder_name.."\\resource\\set\\multiplayer\\units\\"
														-- SET FOLDER MUST NOT BE ARCHIVED! EXTRACT IT TO RESOURCE FOLDER! Maybe this requirment will be removed soon.
	local army = BotApi.Instance.army
	--print(" parsing units for " .. army)

	local catalogs = {irn = "nz_irn.set", alba = "nz_alba.set"}
	local sq = path .. (catalogs[army:lower()] or "nz_units.set")
	readUnitsRaw(sq,units,army)

	
	--print("Number of units read: ", units.count)
end
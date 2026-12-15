-- The eleven main missions the Randomiser plays, with hand-curated data:
--   title       the mission's name
--   minutes     the base of the time-limit complication (+1:30 per target)
--   exclude     Lua patterns of scene actor names never picked as targets
--               (people inside vehicles, behind locked cells, or off-bounds)
--   protect     Lua patterns of loose items the shuffle leaves untouched
--   exit_names  curated human-readable names for the mission's exits in order
--   room_names  curated human-readable names for generated start spot rooms
--
-- levels_generated.lua adds 47's start, the map's exits and the start spots
-- (tools/port/randomiser_levels.py), and this file attaches the curated names.

local Names = require("names")
local generated = require("levels_generated")

local levels = {
  M01 = {
    title = "A Vintage Year",
    minutes = 10,
    exit_names = { "Vineyard Front Gate", "Seaplane Hangar" },
    room_names = {
      M01_Outside_01a = "Vineyard Road",
      M01_Outside_01b = "Vineyard Front Gate",
      M01_YardSmall_01a = "Side Courtyard",
      M01_YardReception_01a = "Main Courtyard",
      M01_Hangar_01 = "Seaplane Hangar",
    },
  },
  M02 = {
    title = "You Better Watch Out...",
    minutes = 12,
    exclude = { "!Pilot$" },
    protect = { "VHSCassette", "Video" },
    exit_names = { "Mountain Pier (Boat)", "Rooftop Helipad" },
    room_names = {
      M02_Mainhouse_Right = "Main Hall East",
      M02_Hallway_103 = "Ground Floor Hallway",
      M02_OutsidePool_101 = "Poolside Terrace",
      M02_PianoBar_101 = "Piano Bar",
      M02_Pier_P01 = "Mountain Pier",
      M02_6th_Helipad_601 = "Rooftop Helipad",
    },
  },
  M03 = {
    title = "Curtains Down",
    minutes = 10,
    protect = { "WW1", "Replica", "Mauser" },
    exit_names = { "Opera House Front Entrance" },
    room_names = {
      M03_Auditorium_Corridor_301 = "Upper Gallery Corridor",
      M03_Auditorium_Corridor_201 = "Second Floor Corridor",
      M03_Auditorium_Corridor_101 = "Ground Gallery Corridor",
      M03_Lobby_101 = "Opera House Lobby",
      M03_Auditorium_101 = "Main Auditorium",
    },
  },
  M04 = {
    title = "Flatline",
    minutes = 8,
    exclude = { "AgentSmith" },
    exit_names = { "Clinic Entrance Gate", "Shoreline Boat Dock" },
    room_names = {
      M04_Out_Main_Yard_01a = "Clinic Grounds",
      M04_MainBld_Reception_101 = "Clinic Reception",
      M04_MainBld_Lobby_101 = "Clinic Lobby",
    },
  },
  M05 = {
    title = "A New Life",
    minutes = 8,
    exclude = { "StakeoutVan!", "BackupGuard" },
    protect = { "Microfilm", "Necklace" },
    exit_names = { "Suburban Street West", "Garbage Truck / Street Exit" },
    room_names = {
      M05_Bottom_A = "Suburban Street West",
      M05_Bottom_C = "Suburban Street East",
      M05_Bottom_D = "Main Street",
    },
  },
  M06 = {
    title = "The Murder of Crows",
    minutes = 12,
    exclude = { "FloatSecretService!", "Politician" },
    protect = { "Diamond", "Case" },
    exit_names = { "Hotel Front Entrance", "French Quarter Crossroads" },
    room_names = {
      M06_RP_Kitchen_101 = "Red Party Kitchen",
      M06_BackAlley_MS_101 = "French Quarter Back Alley",
      ["M06_SS_E-W_105"] = "Bourbon Street",
      M06_SS_Cross_102 = "Main Crossroads",
      ["M06_SS_N-S_103"] = "West Quarter Street",
      ["M06_SS_N-S_109"] = "East Quarter Street",
      ["M06_SS_N-S_110"] = "South Quarter Street",
      M06_BS_Room_101 = "Bookshop",
      M06_BP_Bar_101 = "Blue Party Bar",
      ["M06_SS_E-W_108"] = "Upper Street Balcony",
      M06_Hotel_Lobby_101 = "Hotel Lobby",
    },
  },
  M08 = {
    title = "Death on the Mississippi",
    minutes = 12,
    protect = { "Photo" },
    exit_names = { "Lower Deck Bow", "Stern Escape Boat" },
    room_names = {
      M08_5thD_VIP_Club = "5th Deck VIP Club",
      outside_part02 = "Mid Deck Promenade",
      M08_4thD_Corridor_03 = "4th Deck Corridor",
      outside_part01 = "Lower Deck Bow",
      M08_5thD_VIP_Bar = "5th Deck VIP Bar",
      M08_5thD_restaurant = "5th Deck Restaurant",
      ["M08_4thD_Room_D_01#03"] = "4th Deck Passenger Cabin",
      M08_5thD_VIP_Lounge = "5th Deck VIP Lounge",
      outside_part06 = "Lower Deck Stern",
    },
  },
  M09 = {
    title = "Till Death Do Us Part",
    minutes = 12,
    exit_names = { "South Boathouse Dock", "East Boathouse Hangar" },
    room_names = {
      M09_FrontYard_01a = "Mansion Front Yard",
      M09_GardenTent_101 = "Wedding Garden Tent",
      M09_Ballroom_101 = "Mansion Ballroom",
      M09_FrontYard_01b = "Swamp Dock Path",
      M09_BackYard_01a = "Mansion Back Yard",
      M09_BoatHouseSouth_Room_103 = "South Boathouse",
      M09_BoatHouseEast_Hangar_101 = "East Boathouse Hangar",
    },
  },
  M10 = {
    title = "A House of Cards",
    minutes = 12,
    protect = { "DNA", "Briefcase" },
    exit_names = { "Hotel Main Entrance", "Casino Floor Exit" },
    room_names = {
      ["M10_Hotel_Rooms_BedRoom_701-801#05"] = "7th Floor Suite Bedroom",
      ["M10_Hotel_Rooms_LivingRoom_701-801#07"] = "7th Floor Suite Lounge",
      M10_Lobby_RoomMain_101 = "Hotel Main Lobby",
      M10_Hotel_Corridor_7th_8th_03 = "Upper Hotel Corridor",
      M10_Casino_MainRoom_101 = "Main Casino Floor",
      M10_HotelEntrance_101 = "Hotel Main Entrance",
      M10_Hotel_Corridor_704 = "7th Floor Corridor",
      M10_Lobby_Foyer_101 = "Hotel Foyer",
      ["M10_Hotel_Rooms_BedRoom_701-801#03"] = "Guest Suite Bedroom",
      M10_Casino_Bar_101 = "Casino Bar",
    },
  },
  M11 = {
    title = "A Dance with the Devil",
    minutes = 12,
    exclude = { "Limo" },
    exit_names = { "Tower Main Lobby", "Underground Parking Garage" },
    room_names = {
      M11_1st_Lobby_101 = "Tower Main Lobby",
      M11_Bas_MainRoom_102 = "Hell Party Main Floor",
      M11_Gar_Garage_102 = "Underground Parking Garage",
    },
  },
  M12 = {
    title = "Amendment XXV",
    minutes = 12,
    protect = { "WW_roofbomb", "WW_ovaloffice_bomb" },
    exit_names = { "White House Front Gate", "East Wing Security Gate" },
    room_names = {
      EW_out_front = "White House Front Plaza",
      M12_EW_Museum = "East Wing Museum",
      M12_EW_ArrivelHall = "East Wing Arrival Hall",
    },
  },
}

for id, level in pairs(levels) do
  local data = generated[id] or {}
  local room_names = level.room_names or {}
  local exit_names = level.exit_names or {}
  level.starts = data.starts or {}
  level.exits = data.exits or {}
  for _, spot in ipairs(level.starts) do
    spot.label = room_names[spot.room] or Names.area(spot.room)
  end
  for i, exit in ipairs(level.exits) do
    exit.label = exit_names[i]
      or (exit.start and "Where you came in" or ("Exit by " .. (room_names[exit.room] or Names.area(exit.room))))
    exit.index = i
  end
end

return levels

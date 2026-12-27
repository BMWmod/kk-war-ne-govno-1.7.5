"""Check the ALBA multiplayer roster. Run from any directory with Python 3."""

import argparse
import os
import re
import struct
import sys
import zipfile
from collections import Counter, defaultdict
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
MP = ROOT / "resource/set/multiplayer"
UNITS = MP / "units"
LOC = ROOT / "localization/1.rus/cw"
LAUNCHED = {"alba_quad_air", "alba_eleron_air", "alba_shahed_rail_air", "alba_shahed_rail_carrier"}
LEGACY = {"alba_s2_cu", "alba_kamaz"}
BRIGADES = ("far_cu", "fanb_ve", "sandino_ni", "inter_cu", "art_cu", "avia_cu", "pvo_cu")
SLOTS = {"common": 15, "supl": 10, "extra": 21}
SLOTS.update({b + "_hqcar": n for b, n in zip(BRIGADES, (15, 15, 15, 15, 11, 10, 10))})


def read(path):
    data = path.read_bytes()
    try:
        return data.decode("utf-8-sig")
    except UnicodeDecodeError:
        return data.decode("cp1251")


def rows(path):
    for number, line in enumerate(read(path).splitlines(), 1):
        line = line.strip()
        if line and not line.startswith(";"):
            yield f"{path.name}:{number}", line


def field(line, pattern):
    match = re.search(pattern, line)
    if not match:
        raise ValueError(f"expected {pattern}")
    return match[1]


def compare(errors, label, expected, actual):
    """Compare as multisets so duplicates cannot hide a missing key."""
    expected, actual = Counter(expected), Counter(actual)
    for issue, diff in (("missing", expected - actual), ("unexpected/duplicate", actual - expected)):
        if diff:
            sample = ", ".join(map(str, sorted(diff)[:8]))
            errors.append(f"{label} {issue} ({sum(diff.values())}): {sample}")


def check_army(errors):
    army = read(MP / "armies/alba.set")
    for token in ('{id 9}', '{title "mp/army/alba"}', '/multi/flag_alba"', '/common/flag-alba"'):
        if token not in army:
            errors.append(f"alba.set missing {token}")
    alliances = "\n".join(line for _, line in rows(MP / "games/preset_alliances.inc"))
    red = re.search(r'\{"red"\s+(.*?)\n\}', alliances, re.S)
    if not red or '{armies "alba"}' not in red[1] or alliances.count('{armies "alba"}') != 1:
        errors.append("preset_alliances.inc must register alba only once, on red")

    for source, include in (("soldiers.set", "soldiers_alba.inc"),
                            ("vehicles.set", "nz_alba.set"), ("vehicles_nz.set", "nz_alba.set")):
        if sum(f'(include "{include}")' in line for _, line in rows(UNITS / source)) != 1:
            errors.append(f"{source} must include {include} once")

    flags = {b + "_mp_flag": b for b in BRIGADES}
    flags["persistent_marker_alba"] = "none"
    selected = []
    for where, line in rows(UNITS / "selectors.set"):
        if "s(alba)" not in line:
            continue
        key = field(line, r'^\{"([^"]+)"')
        selected.append(key)
        if key not in flags or f"brig({flags[key]})" not in line or "b(hqcar)" not in line:
            errors.append(f"{where} incorrect selector {key}")
        elif f"i({list(flags).index(key) + 1})" not in line:
            errors.append(f"{where} incorrect selector slot for {key}")
    compare(errors, "selectors.set", flags.keys(), selected)
    for key in flags:
        folder = "persistent_marker" if key == "persistent_marker_alba" else "mp_flag"
        if not (ROOT / "resource/entity/service/for_mp" / folder / (key + ".def")).is_file():
            errors.append(f"missing {key}.def")

    for file in ("presets.inc", "presets_nz.inc", "frontline.set"):
        for where, line in rows(MP / "games" / file):
            if not line.startswith(('{buttons "common supl ', '{commandPoints "*=1;', '{available "vvs ')):
                continue
            # Low-MP land-only menus have no artillery or aircraft slots.
            suffix = "_hqcar" if "{buttons" in line else "=1" if "{commandPoints" in line else ""
            required = BRIGADES[:4] if suffix == "_hqcar" and "vvs_hqcar" not in line else BRIGADES
            for name in required:
                if line.count(name + suffix) != 1:
                    errors.append(f"{where} expected one {name}{suffix}")


def check_cards(errors):
    slots, specials = defaultdict(list), []
    ids, hidden, roles, vehicles = set(), set(), set(), set()
    for where, line in rows(UNITS / "nz_alba.set"):
        try:
            key = field(line, r'^\{"([^"]+)"')
            if key.lower() in ids or key.lower() in hidden:
                errors.append(f"{where} duplicate unit {key}")
            if "{not_for_sale}" in line:
                hidden.add(key.lower())
                continue
            ids.add(key.lower())
            content = field(line, r'\{content "([^"]+)"\}')
            if '"v_explicit"' in line:
                tab = field(line, r'\bb\((\w+)\)')
                slot = field(line, r'\bi\((\d+)\)')
                brigade = field(line, r'\bbrig\((\w+)\)')
                if "s(alba)" not in line:
                    errors.append(f"{where} {key} has no s(alba)")
            else:
                tab = field(line, r'\{button "(\w+)"\}')
                slot = field(line, r'\{icon (\d+)\}')
                tags = field(line, r'\{tags "([^"]+)"\}').split()
                brigade, = [t for t in tags if t in (*BRIGADES, "common")]
                if "alba" not in tags or not key.endswith("(alba)"):
                    errors.append(f"{where} invalid ALBA squad {key}")
            slots[tab].append(int(slot))
            if tab == "extra":
                specials.append(brigade)
            elif ((tab in ("common", "supl") and brigade != "common") or
                  (tab not in ("common", "supl") and tab != brigade + "_hqcar")):
                errors.append(f"{where} {key} has {brigade} in {tab}")

            # Parse every vehicle, including trailers, second transports and empty launchers.
            for item in content.split():
                if item in ("(", ")"):
                    continue
                role = re.fullmatch(r"mp2/alba/(\w+):[1-9]\d*", item)
                if role:
                    roles.add(role[1])
                elif re.fullmatch(r"[\w.-]+", item):
                    vehicles.add(item.lower())
                else:
                    errors.append(f"{where} invalid content token {item}")
        except ValueError as exc:
            errors.append(f"{where} {exc}")

    compare(errors, "purchase tabs", SLOTS.keys(), slots.keys())
    for tab, size in SLOTS.items():
        compare(errors, f"{tab} slots", range(1, size + 1), slots[tab])
    compare(errors, "special purchases", BRIGADES * 3, specials)
    for name in sorted(hidden - vehicles):
        errors.append(f"unused hidden vehicle {name}")
    for name in sorted(vehicles - ids - hidden):
        if name.startswith("alba_"):
            errors.append(f"unregistered ALBA vehicle {name}")
    return ids, roles, vehicles


def check_soldiers(errors, roles):
    registered = []
    for where, line in rows(UNITS / "soldiers_alba.inc"):
        name = re.search(r'\("soldier"\s+breed\((\w+)\)', line)
        if not name or "side(alba)" not in line:
            errors.append(f"{where} invalid ALBA soldier")
        else:
            registered.append(name[1])
    compare(errors, "soldiers_alba.inc", roles, registered)
    folder = ROOT / "resource/set/breed/mp2/alba"
    compare(errors, "ALBA breed files", roles, (p.stem for p in folder.glob("*.set")))
    for path in folder.glob("*.set"):
        if "{breed" not in read(path):
            errors.append(f"{path.name} missing breed")


def definitions(root):
    """Index loose files and ZIP-format PAKs without extracting or changing assets."""
    names = set()
    for directory, _, files in os.walk(root / "resource/entity"):
        for name in files:
            if name.lower().endswith(".def"):
                names.add(name[:-4].lower())
            elif name.lower().endswith(".pak"):
                archive = Path(directory) / name
                try:
                    with zipfile.ZipFile(archive) as pak:
                        names.update(n.replace("\\", "/").rsplit("/", 1)[-1][:-4].lower()
                                     for n in pak.namelist() if n.lower().endswith(".def"))
                except zipfile.BadZipFile as exc:
                    raise ValueError(f"cannot index {archive}: {exc}") from exc
    return names


def check_vehicles(errors, vehicles, cold_war):
    local = definitions(ROOT)
    required = {v for v in vehicles if v.startswith("alba_")} | LAUNCHED | LEGACY
    registry = ROOT / "resource/set/registry/unit.reg"
    records = re.findall(r'^\s*\{"(alba_[^"]+)"\s+\{structure "[^"]+"\}', read(registry), re.M)
    compare(errors, "unit.reg", required, records)
    for name in sorted(required - local):
        errors.append(f"missing local {name}.def")
    if not (cold_war / "resource/entity").is_dir():
        errors.append(f"Cold War missing at {cold_war}. Supply --cold-war MOD_FOLDER to verify external .def files.")
        return
    for name in sorted(vehicles - required - local - definitions(cold_war)):
        errors.append(f"unresolved vehicle {name}.def in mod and Cold War")


def check_translation(errors, filename, keys, human=False):
    text = read(LOC / filename)
    if human:
        # A role with the same name under another faction is not an ALBA translation.
        block = re.search(r'\{"alba"\s*(.*?)^\s*\}', text, re.M | re.S)
        text = block[1] if block else ""
    entries = re.findall(r'^\s*\{\s*"([^"]+)"\s+"((?:[^"\\]|\\.)*)"\s*\}', text, re.M)
    selected = [(key, value) for key, value in entries if key in keys]
    compare(errors, filename, keys, (key for key, _ in selected))
    for key, value in selected:
        if not re.sub(r"<[^>]*>", "", value).strip():
            errors.append(f"{filename} empty translation for {key}")


def check_vehicle_translations(errors, cards, vehicles):
    """Validate physical variants even when their purchase uses another key."""
    variants = {v for v in vehicles if v.startswith("alba_")}
    if len(variants) != 79:
        errors.append(f"expected 79 local ALBA vehicle variants, found {len(variants)}")

    flags = {b + "_mp_flag" for b in BRIGADES}
    vehicle_cards = {c for c in cards if "(" not in c}
    vehicle_keys = variants | LAUNCHED | flags | vehicle_cards
    check_translation(errors, "cw_rus_veh.inc", vehicle_keys)
    check_translation(errors, "../custom/custom_rus_desc.inc", vehicle_keys)
    check_translation(errors, "kk_war_speciality.inc", vehicle_keys | cards)

    # The squad tables use purchase IDs only, including the cards whose ID
    # is also the physical vehicle name.
    check_translation(errors, "cw_rus_squads.inc", cards)
    check_translation(errors, "../custom/custom_rus_desc_squads.inc", cards)
    return len(variants)


def check_icons(errors, cards, cold_war):
    """Test both purchase menu sizes, including frames shared with Cold War."""
    scene = ROOT / "resource/interface/scene"
    archive = cold_war / "resource/interface.pak"
    with zipfile.ZipFile(archive) as pak:
        external = {name.replace("\\", "/").lower() for name in pak.namelist()}
    for folder in ("unit_icon", "unit_icon_small"):
        directory = scene / folder
        keys = cards | {b + "_hqcar" for b in BRIGADES} | {"persistent_marker_alba"}
        for key in sorted(keys):
            ebm = directory / (key + ".ebm")
            frames = re.findall(r'\{frame\s+"([^"]+)"\}', read(ebm))
            if len(frames) != 4 or len(set(frames)) != 4:
                errors.append(f"{ebm.name} expected four unique frames")
            for name in frames:
                frame = directory / name
                if frame.is_file():
                    if frame.stat().st_size <= 18:
                        errors.append(f"{frame.name} empty image")
                elif f"interface/scene/{folder}/{name.lower()}" not in external:
                    errors.append(f"missing {folder}/{name} for {key}")


def check_cab_view(errors, folder, hull):
    """Cast horizontal rays from the front through the centre of each cabin pane."""
    is_100 = hull == "cbaf_hull.ply"
    ports = ([(y, 34.28) for y in (-7.9, 7.9)] +
             [(y, 38.96) for y in (-9.96, -5.405, 0, 5.405, 9.96)]
             if is_100 else [(y, 43.56) for y in (-12.69, -8.44, -4.19, 4.19, 8.44, 12.69)])
    panes = [[] for _ in ports]
    solid = [[] for _ in ports]
    # These four nodes share mirrored Y. The BTR body origin is 22 units above ground.
    for path, z_offset in ((folder.parent / hull, 22), (folder / "far_deck.ply", 0),
                           (folder / "far_cab.ply", 0), (folder / "far_fittings.ply", 0)):
        data = path.read_bytes()
        start = data.index(b"VERT")
        count, stride, _ = struct.unpack_from("<IHH", data, start + 4)
        vertices = [struct.unpack_from("<3f", data, start + 12 + i * stride) for i in range(count)]
        indices = start + 12 + count * stride
        if data[indices:indices+4] != b"INDX":
            raise ValueError(f"{path} missing index buffer")
        for mesh in re.finditer(b"MESH", data[:start]):
            offset = mesh.start()
            first, size, kind = struct.unpack_from("<3I", data, offset + 8)
            if kind != 1796:
                raise ValueError(f"{path} unexpected cabin mesh format {kind}")
            length = data[offset + 24]
            mat = data[offset+25:offset+25+length]
            hits = panes if mat == b"far_window.mtl" else solid
            for i in range(first, first + size):
                a, b, c = (vertices[n] for n in struct.unpack_from("<3H", data, indices + 8 + 6*i))
                if max(a[0], b[0], c[0]) < 26:
                    continue
                by, bz = b[1] - a[1], b[2] - a[2]
                cy, cz = c[1] - a[1], c[2] - a[2]
                det = by*cz - bz*cy
                if abs(det) < 1e-10:
                    continue
                for j, (y, z) in enumerate(ports):
                    dy, dz = -y - .013 - a[1], z - z_offset - a[2]
                    u, v = (dy*cz - dz*cy)/det, (by*dz - bz*dy)/det
                    if min(u, v, 1-u-v) >= 0:
                        hits[j].append(a[0] + u*(b[0]-a[0]) + v*(c[0]-a[0]))
    for point, glass, opaque in zip(ports, panes, solid):
        if len(glass) < 2 or not opaque or max(glass) - max(opaque) < 4:
            errors.append(f"{folder.name} missing glass or blocked cabin view at {point}")


def check_drones(errors):
    """Follow the launch callbacks, including the terminal Shahed carrier."""
    root = ROOT / "resource"
    events = root / "set/interaction_entity"
    modern = root / "entity/-vehicle/-modern"
    quad = modern / "gantrak/-air/Drone_pak/cvadropoter"
    def active(path):
        return " ".join(re.sub(r";[^\n]*", "", read(path)).split())

    scripts = {}
    for parent, key in (("cannon", "drones_ground"), ("Airborne_modern", "drones_air"),
                        ("missile_settings2", "drones_terminal"), ("custom3", "quad")):
        filename = f"alba_{key}.inc"
        if active(events / f"{parent}.inc").count(f'(include "{filename}")') != 1:
            errors.append(f"{parent}.inc must include {filename} once")
        scripts[key] = active(events / filename)
    spawns = re.findall(r'\{ "(alba_\w+)".*?\{spawn "([^"]+)"', scripts["drones_ground"])
    compare(errors, "ALBA catapults", [("alba_eleron_launch", "alba_eleron_air"),
                                       ("alba_shahed_rail", "alba_shahed_rail_air")], spawns)
    if ('spawn "alba_eleron_ammo"' not in scripts["drones_air"] or
            '("loitering_aimed" missilename(alba_shahed_rail))' not in scripts["drones_air"] or
            '("CWPS_proj" missilename(alba_shahed_rail)' not in scripts["drones_terminal"] or
            'missile("alba_shahed_rail_impactor_link")' not in active(
                modern / "proj_2/atgm_carrier/alba_shahed_rail_carrier.def")):
        errors.append("broken ALBA drone recovery or terminal flight")
    logic = scripts["quad"]
    chassis = active(quad / "alba_quad_air.def")
    if ('"alba_quad_pack"' not in active(root / "set/breed/mp2/alba/cu_uav.set") or
            '"alba_quad_ammo"' not in active(root / "set/stuff/air_stuff/alba_quad_pack") or
            'spawn "alba_quad_air" no_normal' not in logic or 'dir_velocity' in logic or
            'on "takeoff" overload' not in logic or 'on "check_takeoff_speed" overload' not in logic or
            'cw_autotakeoff_activated' not in logic or logic.count("drop_orders") != 1 or
            'CW_heli_skeed_chassis' in chassis or 'maxSideSlope 3}' not in chassis or
            'turnRadius 0.35}' not in chassis):
        errors.append("ALBA quadcopter must use the level launch and limited bank/idle radius")
    for folder in (quad, root / "entity/-inventory/air_stuff/drone/cvadropoter_ammo"):
        if (folder / "drone_body_bycawx#alba_cu.dds").stat().st_size <= 128:
            errors.append(f"missing quadcopter texture in {folder}")
    for name in ("drone/cvadropoter_ammo/alba_quad_ammo.def", "rus/eleron_ammo/alba_eleron_ammo.def"):
        path = root / "entity/-inventory/air_stuff" / name
        if '{texmod "alba_cu"}' not in active(path):
            errors.append(f"{path.name} missing packed drone skin")


def material_tga(path, kind):
    name = field(read(path), rf'\{{{kind}\s+"([^"]+)"')
    if name.startswith("$/"):
        return ROOT / "resource/texture/common" / (name[2:] + ".tga")
    return path.parent / (name + ".tga")


def check_equipment(errors):
    """Keep local loadouts and occupied open seats in sync with their GEM resources."""
    root = ROOT / "resource/entity/-vehicle/-modern"
    loadouts = {
        "alba_mohajer6_ve": ('"qaem_irn_release"', '"ababil3_aa_irn_x2 weapon"'),
        "alba_f16c_ve": ('"alba_agm65dx2"', '"alba_gbu10x2 weapon"', '"aim-9lx2"'),
        "alba_su30": ('"alba_x31x4"', '"x59x2"', '"r73x4"'),
        "alba_cbi73m": ('"weapon 9k14mrocket" filling "ammo 9k14m" 1', 'item "ammo 9k14m" 3'),
        "alba_kamaz_grad": ('filling "ammo grad cl" 40', 'item "ammo grad rok" 40'),
        "alba_grad_marti": ('"weapon alba_grad_marti_pu" filling "ammo grad rok" 40',
                            'item "ammo grad rok" 40'),
        "alba_rubezh": ('"alba_p15m_launcher" filling "ammo alba_p15m_round" 2',),
        "alba_moto": ('{Fast 90}',),
        "alba_aapmp100": ('"alba_ks19"', '"PKT"'),
    }
    exposed = {
        "alba_cbaf100": {"charger", "commander"},
        "alba_cbaf115": {"charger"},
        "alba_catap100": {"gunner", "commander"},
        "alba_bmp122": {"gunner", "charger"},
        "alba_brdm120": {"gunner"},
    }
    for path in root.rglob("alba*.def"):
        name = path.stem
        if name not in loadouts and name not in exposed:
            continue
        data = " ".join(re.sub(r";[^\n]*", "", read(path)).split())
        for token in loadouts.get(name, ()):
            if token not in data:
                errors.append(f"{name} missing {token}")
        if name == "alba_mohajer6_ve" and "almas" in data.lower():
            errors.append(f"{name} still uses Almas")
        if name not in exposed:
            continue
        crew = read(path.parent / "crew.ext")
        mdl = read(path.with_suffix(".mdl"))
        compare(errors, name + " exposed crew", exposed[name],
                re.findall(r'\{linkbone\s+"([^"]+)"', crew))
        for role in exposed[name]:
            if not re.search(r'\{bone\s+"' + role + r'"\s+\{(?:Position|Matrix34)', mdl, re.I):
                errors.append(f"{name} missing seat transform for {role}")
        if name.startswith("alba_cbaf"):
            if '"far_interior.ply"' not in mdl or '"seat_m7_mgunner"' not in crew:
                errors.append(f"{name} missing turret interior or DShKM operator pose")
            if name == "alba_cbaf100" and '"seat_mtlb1"' not in crew:
                errors.append(f"{name} missing exposed commander pose")


def check_launcher_supply(errors):
    """Check that the trucks deliver the launchers' actual ammunition variants."""
    root = ROOT / "resource"
    modern = root / "entity/-vehicle/-modern"
    trucks = modern / "car_modern/rus/ural-4320_all/ural-4320_v2"
    rubezh = modern / "art_modern/rus/bm-30_tornado_s/alba_rubezh.def"
    shahed = modern / "air_modern/ir/shahed136/shahed136_rail_irn/alba_shahed_rail.def"

    def active(path):
        return " ".join(re.sub(r";[^\n]*", "", read(path)).split())

    supply = active(root / "set/resupply_alba.inc")
    for branch, vehicle, ammo, loaded in (("avia", shahed, "alba_shahed_rail base", 1),
                                           ("art", rubezh, "alba_p15m_round", 2)):
        macro = f"mp_cwr_alba_{branch}"
        truck = active(trucks / f"alba_{branch}_supply.def")
        if '(include "/set/resupply_alba.inc")' not in truck or f'("{macro}")' not in truck:
            errors.append(f"{branch} truck does not use {macro}")
        if f'filling "ammo {ammo}" {loaded}' not in active(vehicle):
            errors.append(f"{vehicle.name} does not accept {ammo}")
        block = supply.partition(f'(define "{macro}"')[2].partition("(define ")[0]
        entries = re.findall(r'\{item "([^"]+)" (\d+) \{max (\d+)\} \{value (\d+)\}\}', block)
        matches = [(qty, cap, cost) for name, qty, cap, cost in entries if name == ammo + " ammo"]
        if len(matches) != 1 or matches[0][:2] != ("1", "2"):
            errors.append(f"{macro} must supply {ammo} one at a time up to two")
        elif not 0 < 2 * int(matches[0][2]) <= int(field(block, r'\{limit (\d+)\}')):
            errors.append(f"{macro} cannot fund two {ammo} from full stock")

    guns = active(rubezh).partition("{Weaponry")[2].partition("{brain")[0]
    if not re.search(r'"spot" filled.*?\{place "gun" .*?"alba_p15m_launcher".*?\{basic\}', guns):
        errors.append("Rubezh must keep spot first and its launcher primary for empty resupply")
    event = active(root / "set/interaction_entity/alba_rubezh.inc")
    launcher = active(root / "set/stuff/reactive/alba_p15m_launcher.weapon")
    if '{fillingVisible "rocket"}' not in launcher or re.search(r'\{bone (hide|show) "rocket0[01]"', event):
        errors.append("Rubezh missile visibility must follow actual reloads")


def check_materials(errors, vehicles):
    root = ROOT / "resource"
    entity = root / "entity/-vehicle/-modern"
    textures = root / "texture/common/model"
    # More than one vehicle can use the same texmod tag. A missing fin or
    # gun texture silently brings back the original aircraft or mount paint.
    for folder, names, tag in (
        (textures / "btr60_v2", ("btr60_v2",), "albaz"),
        (entity / "cannon_modern/ir/samavat_irn", ("samavat_irn",), "albaz"),
        (textures / "su30_irn", ("body", "body1", "fin_l", "fin_r"), "alba_ve"),
        (textures / "f-16c", ("body",), "alba_ve"),
        (entity / "gantrak/-air/l39", ("7c5a45ea", "cd856bd3"), "alba_cu"),
        (textures / "eleron", ("body", "body1", "body_xx"), "alba_cu"),
        (textures / "shahed136_rail_irn", ("airframe",), "alba_cu"),
    ):
        for name in names:
            path = folder / f"{name}#{tag}.tga"
            if not path.is_file() or path.stat().st_size <= 18:
                errors.append(f"missing or empty {path}")

    duplex = entity / "gantrak/-btr/alba_duplex37"
    mdl = read(duplex / "alba_duplex37.mdl")
    for part in re.findall(r'\{(?:VolumeView|Polyhedron)\s+"([^"]+)"', mdl):
        path = root / part[1:] if part.startswith("/") else duplex / part
        if not path.is_file():
            errors.append(f"Dúplex missing {path}")
    for slot in ("00", "01"):
        recoil = (duplex / f"fire{slot}.anm").read_bytes()
        if f"tube{slot}".encode() not in recoil or b"FRM2" not in recoil:
            errors.append(f"Dúplex missing recoil animation for tube{slot}")
    for ext in ("mtl", "tga"):
        if not (duplex / f"duplex_panels.{ext}").is_file():
            errors.append(f"Dúplex missing duplex_panels.{ext}")

    variants = set()
    for base in (entity, textures):
        for path in base.rglob("*#*.tga"):
            variants.add(path.stem.rsplit("#", 1)[1])
    old_launchers = {"alba_eleron_launch": "eleron_catapult", "alba_shahed_rail": "shahed136_rail_irn"}
    for path in entity.rglob("alba*.def"):
        if path.stem in old_launchers and f'{{props "{old_launchers[path.stem]}"}}' in read(path):
            errors.append(f"{path.name} still triggers the donor launch callback")
        if (path.stem.startswith(("alba_shahed_rail", "alba_quad_air", "alba_eleron_"))
                and path.stem != "alba_shahed_rail_carrier"
                and '{texmod "alba_cu"}' not in read(path)):
            errors.append(f"{path.name} missing ALBA drone skin")
        if path.stem not in vehicles:
            continue
        for skin in re.findall(r'\{texmod\s+"([^"]+)"\}', read(path)):
            if skin not in variants:
                errors.append(f"{path.name} missing texture variation {skin}")
    for material in (entity / "btr_modern/alba").rglob("far_plate.mtl"):
        texture = material_tga(material, "diffuse")
        if not texture.is_file():
            errors.append(f"{material} missing {texture}")

    for model in ("alba_cbaf100", "alba_cbaf115", "alba_catap100"):
        folder = entity / "btr_modern/alba" / model
        mdl = read(folder / f"{model}.mdl")
        for ref in re.findall(r'\{(?:VolumeView|Polyhedron|File)\s+"([^"]+)"', mdl, re.I):
            part = root / ref[1:] if ref.startswith("/") else folder / ref
            if not part.is_file():
                errors.append(f"{model} missing {part}")
        if "cbaf" in model:
            if 'nso_t55am83_mgun_dshkm.ply' not in mdl or '"foresight3"' not in mdl:
                errors.append(f"{model} missing DShKM mesh or aiming node")
            if re.search(r'VolumeView\s+"[^"]*/tank_modern/[^"]*/turret\.ply"', mdl, re.I):
                errors.append(f"{model} inherited a visible tank turret")
            # A tinted opaque hatch or the base BTR body would conceal the crew compartment.
            hull = "cbaf_hull.ply" if model.endswith("100") else "cbaf_hull115.ply"
            if hull not in mdl or '"far_cab.ply"' not in mdl:
                errors.append(f"{model} missing cabin or hull with window openings")
            windows = folder / ("far_cab.ply" if model.endswith("100") else "far_deck.ply")
            if b"far_window.mtl" not in windows.read_bytes().partition(b"VERT")[0]:
                errors.append(f"{model} missing window submesh")
            glass = read(folder / "far_window.mtl")
            if "{blend blend}" not in glass or '"$/model/alba/far_window"' not in glass:
                errors.append(f"{model} incorrect glass material")
            with (textures / "alba/far_window.dds").open("rb") as src:
                window = src.read(144)
            if window[:4] != b"DDS " or window[84:88] != b"DXT5" or len(window) < 144:
                errors.append(f"{model} missing DXT5 glass texture")
            check_cab_view(errors, folder, hull)
        names = ["far_plate", "far_detail"]
        if "cbaf" in model:
            names.append("far_panels")
        for name in names:
            material = folder / f"{name}.mtl"
            sizes = set()
            for kind in ("diffuse", "bump", "specular"):
                texture = material_tga(material, kind)
                with texture.open("rb") as src:
                    hdr = src.read(18)
                w = int.from_bytes(hdr[12:14], "little")
                h = int.from_bytes(hdr[14:16], "little")
                if (len(hdr) != 18 or not w or not h or hdr[2] != 2 or hdr[16] != 24
                        or texture.stat().st_size != 18 + 3 * w * h):
                    errors.append(f"{model} invalid or truncated TGA {texture}")
                sizes.add((w, h))
            if len(sizes) != 1:
                errors.append(f"{model} mismatched texture dimensions for {name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cold-war", type=Path, default=ROOT.parent / "cold war 1_7_5",
                        help="Cold War mod directory containing resource/entity")
    args = parser.parse_args()
    errors = []
    try:
        check_army(errors)
        cards, roles, vehicles = check_cards(errors)
        check_soldiers(errors, roles)
        check_vehicles(errors, vehicles, args.cold_war)
        localized = check_vehicle_translations(errors, cards, vehicles)
        check_translation(errors, "cw_rus_human.inc", roles, human=True)
        if (args.cold_war / "resource/entity").is_dir():
            check_icons(errors, cards | LAUNCHED, args.cold_war)
        check_drones(errors)
        check_equipment(errors)
        check_launcher_supply(errors)
        check_materials(errors, vehicles | LAUNCHED)
    except (OSError, ValueError, IndexError, struct.error, zipfile.BadZipFile) as exc:
        errors.append(str(exc))
    for problem in errors:
        print(f"ERROR: {problem}", file=sys.stderr)
    if errors:
        return 1
    print(f"ALBA OK: 7 HQs, 116 regular + 21 special purchases, {len(roles)} roles, "
          f"{len(vehicles)} roster vehicles, {localized} local variants + {len(LAUNCHED)} launched. "
          "Registrations, Russian labels, icons and skin tags verified.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

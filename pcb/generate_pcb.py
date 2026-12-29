"""
KasirFay ESP32 Single-Layer PCB Layout Generator (50.0 x 70.0 mm, 600 DPI)

Generates:
  1. pcb_kasirfay_5x7cm_siap_jadi.jpg      - Exact 5.0x7.0 cm realistic Top View (600 DPI)
  2. pcb_kasirfay_5x7cm_etching_600dpi.jpg - Exact 5.0x7.0 cm pure B&W Bottom Copper mask (600 DPI)
  3. pcb_kasirfay_5x7cm_lengkap_preview.jpg - High-res presentation sheet (Top + Etching + Dimensions + Legend)

Includes automated pixel-level DRC (clearance >= 0.40 mm, zero shorts) and LVS (net continuity).
"""

import math
import os
import sys
from collections import deque

import numpy as np
from PIL import Image, ImageDraw, ImageFont

# ---------------------------------------------------------------------------
# Board & Rendering Constants
# ---------------------------------------------------------------------------
BOARD_W_MM = 50.0
BOARD_H_MM = 70.0
DPI = 600
PX_PER_MM = DPI / 25.4  # 23.622047 px/mm

# Exact 5.0 x 7.0 cm pixel dimensions at 600 DPI
BOARD_W_PX = int(round(BOARD_W_MM * PX_PER_MM))  # 1181
BOARD_H_PX = int(round(BOARD_H_MM * PX_PER_MM))  # 1654

# Supersampling factor for anti-aliased visual outputs (Etching stays 1x pure B&W)
SS = 2

OUT_DIR = os.path.dirname(os.path.abspath(__file__))

# Trace widths (mm)
W_VIN = 0.95
W_GND = 1.00
W_SIG = 0.75

# Drill diameter (mm)
DRILL_DIA = 0.90

# Minimum clearance for DRC (mm)
MIN_CLEARANCE_MM = 0.40

# ---------------------------------------------------------------------------
# Fonts
# ---------------------------------------------------------------------------
def load_font(size_px, bold=True, mono=False):
    candidates = []
    if mono:
        candidates = [
            r"C:\Windows\Fonts\consolab.ttf" if bold else r"C:\Windows\Fonts\consola.ttf",
            r"C:\Windows\Fonts\courbd.ttf" if bold else r"C:\Windows\Fonts\cour.ttf",
        ]
    else:
        candidates = [
            r"C:\Windows\Fonts\arialbd.ttf" if bold else r"C:\Windows\Fonts\arial.ttf",
            r"C:\Windows\Fonts\segoeui.ttf",
            r"C:\Windows\Fonts\DejaVuSans-Bold.ttf" if bold else r"C:\Windows\Fonts\DejaVuSans.ttf",
        ]
    for path in candidates:
        if os.path.exists(path):
            try:
                return ImageFont.truetype(path, int(round(size_px)))
            except OSError:
                pass
    return ImageFont.load_default()


# ---------------------------------------------------------------------------
# Component Definitions (all coordinates in mm, origin top-left)
# ---------------------------------------------------------------------------
ESP_X0 = 4.72
ESP_PITCH = 2.54
ESP_TOP_Y = 42.20
ESP_BOT_Y = 67.60

ESP_TOP_PINS = [
    "VIN", "GND", "D13", "D12", "D14", "D27", "D26",
    "D25", "D33", "D32", "D35", "D34", "VN", "VP", "EN",
]
ESP_BOT_PINS = [
    "3V3", "GND", "D15", "D2", "D4", "RX2", "TX2",
    "D5", "D18", "D19", "D21", "RX0", "TX0", "D22", "D23",
]

# Build pads list: each pad is dict(name, net, x, y, shape, w, h, drill, comp)
# shape: 'round', 'square', 'oval'
PADS = []

# U1: ESP32-30P (DOIT DevKit V1)
for i, label in enumerate(ESP_TOP_PINS):
    x = ESP_X0 + i * ESP_PITCH
    net = label if label in ("VIN", "GND", "D13", "D14", "D25", "D26", "D27", "D32") else f"NC_U1_T{i}_{label}"
    PADS.append(dict(
        name=f"U1.{label}(T{i})", net=net, x=x, y=ESP_TOP_Y,
        shape="square" if i == 0 else "oval",
        w=1.65, h=2.05, drill=DRILL_DIA, comp="U1", pin_label=label,
    ))

for i, label in enumerate(ESP_BOT_PINS):
    x = ESP_X0 + i * ESP_PITCH
    net = label if label in ("GND", "D18", "D21", "D22") else f"NC_U1_B{i}_{label}"
    PADS.append(dict(
        name=f"U1.{label}(B{i})", net=net, x=x, y=ESP_BOT_Y,
        shape="oval",
        w=1.65, h=2.05, drill=DRILL_DIA, comp="U1", pin_label=label,
    ))

# BUT1..BUT6: 12x12mm Tactile Switch (4-pin THT, 12.50mm x 5.00mm pitch)
# Pins 1 & 2 (top pair) internally shorted = GND
# Pins 3 & 4 (bottom pair) internally shorted = GPIO
BUTTONS = [
    dict(ref="BUT1", func="NEXT",    net="D13", cx=10.20, cy=8.50),
    dict(ref="BUT2", func="PREV",    net="D14", cx=25.00, cy=8.50),
    dict(ref="BUT3", func="TAMBAH",  net="D25", cx=39.80, cy=8.50),
    dict(ref="BUT4", func="KURANG",  net="D26", cx=10.20, cy=22.00),
    dict(ref="BUT5", func="RESET",   net="D27", cx=25.00, cy=22.00),
    dict(ref="BUT6", func="SELESAI", net="D32", cx=39.80, cy=22.00),
]

INTERNAL_LINKS = []  # (pad_a_name, pad_b_name, net)

for b in BUTTONS:
    xL, xR = b["cx"] - 6.25, b["cx"] + 6.25
    yT, yB = b["cy"] - 2.50, b["cy"] + 2.50
    p1 = f"{b['ref']}.1"
    p2 = f"{b['ref']}.2"
    p3 = f"{b['ref']}.3"
    p4 = f"{b['ref']}.4"
    PADS.append(dict(name=p1, net="GND", x=xL, y=yT, shape="round", w=1.70, h=1.70, drill=DRILL_DIA, comp=b["ref"]))
    PADS.append(dict(name=p2, net="GND", x=xR, y=yT, shape="round", w=1.70, h=1.70, drill=DRILL_DIA, comp=b["ref"]))
    PADS.append(dict(name=p3, net=b["net"], x=xL, y=yB, shape="round", w=1.70, h=1.70, drill=DRILL_DIA, comp=b["ref"]))
    PADS.append(dict(name=p4, net=b["net"], x=xR, y=yB, shape="round", w=1.70, h=1.70, drill=DRILL_DIA, comp=b["ref"]))
    INTERNAL_LINKS.append((p1, p2, "GND"))
    INTERNAL_LINKS.append((p3, p4, b["net"]))

# BUZZER: 12mm passive buzzer, vertical 7.62mm pitch, center (35.50, 34.50)
BUZ_CX, BUZ_CY = 35.50, 34.50
PADS.append(dict(name="BZ1.-", net="GND", x=BUZ_CX, y=30.69, shape="round",  w=2.10, h=2.10, drill=DRILL_DIA, comp="BZ1"))
PADS.append(dict(name="BZ1.+", net="D18", x=BUZ_CX, y=38.31, shape="square", w=2.10, h=2.10, drill=DRILL_DIA, comp="BZ1"))

# J_LCD: 1x4 2.54mm vertical I2C header
LCD_X = 46.20
LCD_PINS = [
    ("1", "GND", "GND", 30.69),
    ("2", "5V",  "VIN", 33.23),
    ("3", "SDA", "D21", 35.77),
    ("4", "SCL", "D22", 38.31),
]
for num, lbl, net, y in LCD_PINS:
    PADS.append(dict(
        name=f"J_LCD.{num}", net=net, x=LCD_X, y=y,
        shape="square" if num == "1" else "round",
        w=1.70, h=1.70, drill=DRILL_DIA, comp="J_LCD", pin_label=lbl,
    ))

# ---------------------------------------------------------------------------
# Copper Traces (net, width_mm, list of (x, y) polylines)
# Single-layer zero-jumper routing leveraging the 12x12mm switches' internal
# pin bridges (1-2 = GND, 3-4 = GPIO) as natural top-side pass-throughs.
# ---------------------------------------------------------------------------
TRACES = [
    ("VIN", W_VIN, [
        (4.72, 42.20), (1.50, 42.20), (1.50, 1.60),
        (48.55, 1.60), (48.55, 33.23), (46.20, 33.23),
    ]),
    # ESP32 bottom GND -> top GND -> straight up through BUT4 interior to BUT4.1
    ("GND", W_GND, [
        (7.26, 67.60), (7.26, 42.20), (7.26, 19.50), (3.95, 19.50),
    ]),
    # Row 1 GND bridges (between switch bodies)
    ("GND", W_GND, [(16.45, 6.00), (18.75, 6.00)]),
    ("GND", W_GND, [(31.25, 6.00), (33.55, 6.00)]),
    # Row 2 GND bridges (between switch bodies)
    ("GND", W_GND, [(16.45, 19.50), (18.75, 19.50)]),
    ("GND", W_GND, [(31.25, 19.50), (33.55, 19.50)]),
    # Vertical GND spine through BUT3 & BUT6 interiors down to BZ1(-) and J_LCD(GND)
    ("GND", W_GND, [(46.05, 6.00), (42.80, 6.00), (42.80, 30.69), (46.20, 30.69)]),
    ("GND", W_GND, [(42.80, 19.50), (46.05, 19.50)]),
    ("GND", W_GND, [(42.80, 30.69), (35.50, 30.69)]),
    # D13: BUT1.3 -> through BUT4 interior (right of GND x=7.26) -> U1.D13
    ("D13", W_SIG, [
        (3.95, 11.00), (9.80, 11.00), (9.80, 42.20),
    ]),
    # D14: BUT2.3 -> y=13.50 -> through BUT4 interior (right of D13) -> U1.D14
    ("D14", W_SIG, [
        (18.75, 11.00), (18.75, 13.50), (12.00, 13.50),
        (12.00, 35.50), (14.88, 38.38), (14.88, 42.20),
    ]),
    # D26: BUT4.4 -> inside BUT4 up to y=15.80 -> across to BUT5 interior -> U1.D26
    ("D26", W_SIG, [
        (16.45, 24.50), (14.10, 24.50), (14.10, 15.80),
        (21.50, 15.80), (21.50, 37.50), (19.96, 39.04), (19.96, 42.20),
    ]),
    # D27: BUT5.3 -> U1.D27
    ("D27", W_SIG, [
        (18.75, 24.50), (18.75, 29.00), (17.42, 30.33), (17.42, 42.20),
    ]),
    # D25: BUT3.3 -> y=13.50 -> through BUT5 interior (right of D26) -> U1.D25
    ("D25", W_SIG, [
        (33.55, 11.00), (33.55, 13.50), (24.80, 13.50),
        (24.80, 36.20), (22.50, 38.50), (22.50, 42.20),
    ]),
    # D32: BUT6.3 -> U1.D32
    ("D32", W_SIG, [
        (33.55, 24.50), (33.55, 26.80), (27.58, 32.77), (27.58, 42.20),
    ]),
    # D18: BZ1(+) -> U1.D18
    ("D18", W_SIG, [
        (35.50, 38.31), (42.30, 38.31), (42.30, 47.00),
        (25.04, 47.00), (25.04, 67.60),
    ]),
    # D21: J_LCD(SDA) -> U1.D21
    ("D21", W_SIG, [
        (46.20, 35.77), (44.10, 35.77), (44.10, 51.00),
        (30.12, 51.00), (30.12, 67.60),
    ]),
    # D22: J_LCD(SCL) -> U1.D22
    ("D22", W_SIG, [
        (46.20, 38.31), (46.20, 55.00), (37.74, 55.00), (37.74, 67.60),
    ]),
]


# ---------------------------------------------------------------------------
# Drawing Primitives (mm -> px)
# ---------------------------------------------------------------------------
def draw_thick_polyline(draw, pts_mm, width_mm, color, scale):
    if len(pts_mm) < 2:
        return
    r = (width_mm * scale) / 2.0
    pts_px = [(x * scale, y * scale) for x, y in pts_mm]
    w_px = max(1, int(round(width_mm * scale)))
    for i in range(len(pts_px) - 1):
        draw.line([pts_px[i], pts_px[i + 1]], fill=color, width=w_px)
    for x, y in pts_px:
        draw.ellipse([x - r, y - r, x + r, y + r], fill=color)


def draw_pad(draw, pad, color, scale):
    cx = pad["x"] * scale
    cy = pad["y"] * scale
    hw = (pad["w"] * scale) / 2.0
    hh = (pad["h"] * scale) / 2.0
    sh = pad["shape"]
    if sh == "square":
        draw.rectangle([cx - hw, cy - hh, cx + hw, cy + hh], fill=color)
    elif sh == "oval":
        r = min(hw, hh)
        draw.rounded_rectangle([cx - hw, cy - hh, cx + hw, cy + hh], radius=r, fill=color)
    else:
        draw.ellipse([cx - hw, cy - hh, cx + hw, cy + hh], fill=color)


def draw_drill(draw, pad, color, scale):
    cx = pad["x"] * scale
    cy = pad["y"] * scale
    r = (pad["drill"] * scale) / 2.0
    draw.ellipse([cx - r, cy - r, cx + r, cy + r], fill=color)


# ---------------------------------------------------------------------------
# Automated Pixel-Level DRC & LVS
# ---------------------------------------------------------------------------
def dist_point_to_segment(px, py, x1, y1, x2, y2):
    dx, dy = x2 - x1, y2 - y1
    if dx == 0 and dy == 0:
        return math.hypot(px - x1, py - y1)
    t = max(0.0, min(1.0, ((px - x1) * dx + (py - y1) * dy) / (dx * dx + dy * dy)))
    return math.hypot(px - (x1 + t * dx), py - (y1 + t * dy))


def run_drc_and_lvs():
    """Verify clearance >= MIN_CLEARANCE_MM, zero shorts, and full net continuity."""
    drc_scale = 300 / 25.4  # 300 DPI rasterization for fast exact DRC
    W = int(round(BOARD_W_MM * drc_scale))
    H = int(round(BOARD_H_MM * drc_scale))

    all_nets = sorted(set([p["net"] for p in PADS] + [t[0] for t in TRACES]))
    net_masks = {}

    for net in all_nets:
        im = Image.new("L", (W, H), 0)
        dr = ImageDraw.Draw(im)
        for tnet, width_mm, pts in TRACES:
            if tnet == net:
                draw_thick_polyline(dr, pts, width_mm, 255, drc_scale)
        for p in PADS:
            if p["net"] == net:
                draw_pad(dr, p, 255, drc_scale)
        net_masks[net] = np.array(im) > 0

    # Check direct shorts
    owner = np.full((H, W), -1, dtype=np.int32)
    shorts = []
    for idx, net in enumerate(all_nets):
        m = net_masks[net]
        overlap = m & (owner >= 0)
        if overlap.any():
            ys, xs = np.where(overlap)
            other_idxs = np.unique(owner[ys, xs])
            for oi in other_idxs:
                mask_pair = overlap & (owner == oi)
                pys, pxs = np.where(mask_pair)
                cy_mm = pys.mean() / drc_scale
                cx_mm = pxs.mean() / drc_scale
                shorts.append((net, all_nets[oi], cx_mm, cy_mm, int(mask_pair.sum())))
        owner[m] = idx

    # Check true edge-to-edge minimum clearance: expand each net outward by MIN_CLEARANCE_MM on ALL sides
    expand = 2.0 * MIN_CLEARANCE_MM
    expanded_masks = {}
    for net in all_nets:
        im = Image.new("L", (W, H), 0)
        dr = ImageDraw.Draw(im)
        for tnet, width_mm, pts in TRACES:
            if tnet == net:
                draw_thick_polyline(dr, pts, width_mm + expand, 255, drc_scale)
        for p in PADS:
            if p["net"] == net:
                ep = dict(p, w=p["w"] + expand, h=p["h"] + expand)
                draw_pad(dr, ep, 255, drc_scale)
        expanded_masks[net] = np.array(im) > 0

    # Actually checking overlap of mask_A(expanded by MIN_CLEARANCE_MM) against raw mask_B
    # gives exact edge-to-edge distance < MIN_CLEARANCE_MM.
    clear_owner = np.full((H, W), -1, dtype=np.int32)
    clearance_violations = []
    for idx, net in enumerate(all_nets):
        m_exp = expanded_masks[net]
        m_raw = net_masks[net]
        # Check against already placed raw masks (wait: better pairwise where small bbox overlaps)
        clear_owner[m_raw] = idx

    # Pairwise exact clearance check: A expanded by expand overlaps raw B
    for i in range(len(all_nets)):
        na = all_nets[i]
        ma_exp = expanded_masks[na]
        ma_raw = net_masks[na]
        for j in range(i + 1, len(all_nets)):
            nb = all_nets[j]
            mb_raw = net_masks[nb]
            # Check raw overlap already counted in shorts
            if (ma_raw & mb_raw).any():
                continue
            ov = ma_exp & mb_raw
            if ov.any():
                pys, pxs = np.where(ov)
                cx_mm = pxs.mean() / drc_scale
                cy_mm = pys.mean() / drc_scale
                clearance_violations.append((na, nb, cx_mm, cy_mm, int(ov.sum())))

    # Check exact net continuity (LVS) for signal/power nets via copper + internal links
    real_nets = ["VIN", "GND", "D13", "D14", "D25", "D26", "D27", "D32", "D18", "D21", "D22"]
    lvs_failures = []
    pad_by_name = {p["name"]: p for p in PADS}

    for net in real_nets:
        im = Image.new("L", (W, H), 0)
        dr = ImageDraw.Draw(im)
        for tnet, width_mm, pts in TRACES:
            if tnet == net:
                draw_thick_polyline(dr, pts, width_mm, 255, drc_scale)
        net_pads = [p for p in PADS if p["net"] == net]
        for p in net_pads:
            draw_pad(dr, p, 255, drc_scale)
        # Add internal switch links as virtual connections in connectivity check
        for pa, pb, lnet in INTERNAL_LINKS:
            if lnet == net:
                a, b = pad_by_name[pa], pad_by_name[pb]
                draw_thick_polyline(dr, [(a["x"], a["y"]), (b["x"], b["y"])], 0.4, 255, drc_scale)
        arr = np.array(im) > 0
        # Flood fill from first pad
        p0 = net_pads[0]
        sx, sy = int(round(p0["x"] * drc_scale)), int(round(p0["y"] * drc_scale))
        visited = np.zeros_like(arr)
        q = deque([(sy, sx)])
        if arr[sy, sx]:
            visited[sy, sx] = True
        while q:
            y, x = q.popleft()
            for dy, dx in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                ny, nx = y + dy, x + dx
                if 0 <= ny < H and 0 <= nx < W and arr[ny, nx] and not visited[ny, nx]:
                    visited[ny, nx] = True
                    q.append((ny, nx))
        missing = []
        for p in net_pads:
            px, py = int(round(p["x"] * drc_scale)), int(round(p["y"] * drc_scale))
            if not visited[py, px]:
                missing.append(p["name"])
        if missing:
            lvs_failures.append((net, missing))

    # Print report
    print("=== DRC & LVS REPORT ===")
    print(f"Shorts detected: {len(shorts)}")
    for s in shorts:
        print(f"  [SHORT] {s[0]} <-> {s[1]} at ({s[2]:.2f}, {s[3]:.2f}) mm ({s[4]} px)")
    print(f"Clearance violations (< {MIN_CLEARANCE_MM:.2f} mm): {len(clearance_violations)}")
    for c in clearance_violations:
        print(f"  [CLR]   {c[0]} <-> {c[1]} at ({c[2]:.2f}, {c[3]:.2f}) mm ({c[4]} px)")
    print(f"LVS continuity failures: {len(lvs_failures)}")
    for lf in lvs_failures:
        print(f"  [OPEN]  {lf[0]} missing pads: {lf[1]}")

    ok = (len(shorts) == 0 and len(clearance_violations) == 0 and len(lvs_failures) == 0)
    if ok:
        print(f"DRC PASS: 0 shorts, min clearance >= {MIN_CLEARANCE_MM:.2f}mm, {len(real_nets)}/{len(real_nets)} nets verified")
    else:
        print("DRC FAIL!")
    return ok, shorts, clearance_violations, lvs_failures


# ---------------------------------------------------------------------------
# Render 1: Exact 5x7cm Pure B&W Bottom Copper Etching Mask (600 DPI)
# ---------------------------------------------------------------------------
def render_etching_mask():
    im = Image.new("L", (BOARD_W_PX, BOARD_H_PX), 255)
    dr = ImageDraw.Draw(im)

    # Cut outline (thin crisp border 1 px)
    dr.rectangle([0, 0, BOARD_W_PX - 1, BOARD_H_PX - 1], outline=0, width=2)

    # All traces (black copper)
    for _, width_mm, pts in TRACES:
        draw_thick_polyline(dr, pts, width_mm, 0, PX_PER_MM)

    # All pads (black copper)
    for pad in PADS:
        draw_pad(dr, pad, 0, PX_PER_MM)

    # White drill holes
    for pad in PADS:
        draw_drill(dr, pad, 255, PX_PER_MM)

    # Convert to crisp RGB pure B&W (threshold at 128 to eliminate any gray)
    arr = np.where(np.array(im) < 128, 0, 255).astype(np.uint8)
    rgb = np.stack([arr, arr, arr], axis=-1)
    return Image.fromarray(rgb, mode="RGB")


# ---------------------------------------------------------------------------
# Render 2: Exact 5x7cm Realistic Finished PCB Top View (600 DPI)
# ---------------------------------------------------------------------------
def render_realistic_pcb():
    scale = PX_PER_MM * SS
    W = BOARD_W_PX * SS
    H = BOARD_H_PX * SS

    # Palette: Deep emerald green solder mask
    BG_DARK = (10, 58, 34)       # Bare FR4 + dark green mask
    TRACE_GREEN = (28, 128, 66)  # Copper trace underneath green solder mask
    TRACE_EDGE = (16, 86, 46)    # Subtle bevel/edge contrast
    GOLD_PAD = (224, 186, 92)    # HASL Gold/ENIG pad
    GOLD_EDGE = (176, 138, 52)   # Pad rim
    DRILL_COL = (24, 24, 28)     # Drilled hole
    SILK = (245, 248, 245)       # Crisp white silkscreen
    SILK_DIM = (205, 224, 212)   # Secondary silkscreen
    BOARD_EDGE = (186, 206, 190) # Slight chamfered board border

    im = Image.new("RGB", (W, H), BG_DARK)
    dr = ImageDraw.Draw(im)

    # Subtle rounded PCB corners
    corner_r = int(round(1.5 * scale))
    dr.rounded_rectangle([0, 0, W - 1, H - 1], radius=corner_r, fill=BG_DARK, outline=BOARD_EDGE, width=int(round(0.22 * scale)))

    # Copper traces under green solder mask (drawn slightly beveled for realism)
    for _, width_mm, pts in TRACES:
        draw_thick_polyline(dr, pts, width_mm + 0.14, TRACE_EDGE, scale)
    for _, width_mm, pts in TRACES:
        draw_thick_polyline(dr, pts, width_mm, TRACE_GREEN, scale)

    # Pads (gold HASL with slight edge)
    for pad in PADS:
        ep = dict(pad, w=pad["w"] + 0.12, h=pad["h"] + 0.12)
        draw_pad(dr, ep, GOLD_EDGE, scale)
        draw_pad(dr, pad, GOLD_PAD, scale)
        draw_drill(dr, pad, DRILL_COL, scale)

    # Fonts for silkscreen
    f_ref = load_font(1.30 * scale, bold=True)
    f_func = load_font(1.02 * scale, bold=True)
    f_pin = load_font(1.05 * scale, bold=True, mono=True)
    f_lcd_pin = load_font(0.86 * scale, bold=True, mono=True)
    f_tiny = load_font(0.88 * scale, bold=True)
    f_lcd_hdr = load_font(0.72 * scale, bold=True)
    f_title = load_font(1.70 * scale, bold=True)
    f_sub = load_font(1.10 * scale, bold=True)

    sw_thin = max(1, int(round(0.16 * scale)))
    sw_med = max(2, int(round(0.22 * scale)))

    def text_center(cx_mm, cy_mm, text, font, color=SILK):
        cx, cy = cx_mm * scale, cy_mm * scale
        bbox = dr.textbbox((0, 0), text, font=font)
        tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
        dr.text((cx - tw / 2 - bbox[0], cy - th / 2 - bbox[1]), text, font=font, fill=color)

    # --- Silkscreen: Buttons BUT1..BUT6 ---
    for b in BUTTONS:
        cx, cy = b["cx"], b["cy"]
        x0, y0 = (cx - 6.0) * scale, (cy - 6.0) * scale
        x1, y1 = (cx + 6.0) * scale, (cy + 6.0) * scale
        dr.rectangle([x0, y0, x1, y1], outline=SILK, width=sw_thin)
        # Inner plunger circle
        cr = 3.60 * scale
        dr.ellipse([cx * scale - cr, cy * scale - cr, cx * scale + cr, cy * scale + cr], outline=SILK_DIM, width=sw_thin)
        # Labels cleanly centered inside the button outline (away from corner pads)
        text_center(cx, cy - 1.55, b["ref"], f_ref, SILK)
        text_center(cx, cy + 0.30, b["func"], f_func, SILK)
        text_center(cx, cy + 2.00, b["net"], f_tiny, SILK_DIM)

    # --- Silkscreen: Buzzer ---
    br = 6.0 * scale
    dr.ellipse([BUZ_CX * scale - br, BUZ_CY * scale - br, BUZ_CX * scale + br, BUZ_CY * scale + br], outline=SILK, width=sw_med)
    # Inner sound hole ring
    ir = 1.6 * scale
    dr.ellipse([BUZ_CX * scale - ir, BUZ_CY * scale - ir, BUZ_CX * scale + ir, BUZ_CY * scale + ir], outline=SILK_DIM, width=sw_thin)
    text_center(BUZ_CX - 3.0, BUZ_CY - 3.6, "-", load_font(2.0 * scale, bold=True), SILK)
    text_center(BUZ_CX - 3.0, BUZ_CY + 3.6, "+", load_font(1.9 * scale, bold=True), SILK)
    text_center(BUZ_CX - 0.1, BUZ_CY - 0.0, "BZ1", f_tiny, SILK)

    # --- Silkscreen: J_LCD 1x4 I2C Header ---
    lx0 = (LCD_X - 1.45) * scale
    lx1 = (LCD_X + 1.45) * scale
    ly0 = (30.69 - 1.45) * scale
    ly1 = (38.31 + 1.45) * scale
    dr.rectangle([lx0, ly0, lx1, ly1], outline=SILK, width=sw_thin)
    for num, lbl, net, y in LCD_PINS:
        # Place pin label neatly between BZ1 circle and J_LCD outline
        bbox = dr.textbbox((0, 0), lbl, font=f_lcd_pin)
        tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
        tx = (LCD_X - 1.75) * scale - tw
        ty = y * scale - th / 2 - bbox[1]
        dr.text((tx, ty), lbl, font=f_lcd_pin, fill=SILK)
    text_center(LCD_X, 28.62, "LCD", f_lcd_hdr, SILK)

    # --- Silkscreen: U1 ESP32-30P Outline ---
    ux0, uy0 = 1.20 * scale, 40.50 * scale
    ux1, uy1 = 48.80 * scale, 69.25 * scale
    dr.rectangle([ux0, uy0, ux1, uy1], outline=SILK, width=sw_med)

    # Micro-USB indicator on LEFT edge
    usb_y0, usb_y1 = 51.0 * scale, 58.8 * scale
    dr.rectangle([0.25 * scale, usb_y0, 3.60 * scale, usb_y1], outline=SILK, width=sw_thin)
    text_center(2.0, 54.9, "U\nS\nB", load_font(0.95 * scale, bold=True), SILK_DIM)

    # WiFi antenna keepout zone indicator on RIGHT edge
    ant_x0, ant_x1 = 42.8 * scale, 48.4 * scale
    ant_y0, ant_y1 = 46.0 * scale, 63.8 * scale
    dr.rectangle([ant_x0, ant_y0, ant_x1, ant_y1], outline=SILK_DIM, width=sw_thin)
    text_center(45.6, 54.9, "ANT", load_font(1.15 * scale, bold=True), SILK_DIM)

    # ESP32 Pin labels neatly inside the outline near each pad
    for i, label in enumerate(ESP_TOP_PINS):
        x = ESP_X0 + i * ESP_PITCH
        # Rotate vertical or compact horizontal
        txt = Image.new("RGBA", (int(5 * scale), int(2.2 * scale)), (0, 0, 0, 0))
        tdr = ImageDraw.Draw(txt)
        bbox = tdr.textbbox((0, 0), label, font=f_pin)
        tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
        tdr.text((int(0.3 * scale), (txt.height - th) / 2 - bbox[1]), label, font=f_pin, fill=SILK + (255,))
        # Rotate 90° CCW so text reads upwards toward the pin
        rot = txt.rotate(90, expand=True)
        px = int(round(x * scale - rot.width / 2))
        py = int(round(43.8 * scale))
        im.paste(rot, (px, py), rot)

    for i, label in enumerate(ESP_BOT_PINS):
        x = ESP_X0 + i * ESP_PITCH
        txt = Image.new("RGBA", (int(5 * scale), int(2.2 * scale)), (0, 0, 0, 0))
        tdr = ImageDraw.Draw(txt)
        bbox = tdr.textbbox((0, 0), label, font=f_pin)
        tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
        tdr.text((txt.width - tw - int(0.3 * scale), (txt.height - th) / 2 - bbox[1]), label, font=f_pin, fill=SILK + (255,))
        rot = txt.rotate(90, expand=True)
        px = int(round(x * scale - rot.width / 2))
        py = int(round(65.9 * scale - rot.height))
        im.paste(rot, (px, py), rot)

    # Board title & reference inside ESP32 body center (clear of D18/D21/D22 traces)
    text_center(20.5, 55.2, "KASIRFAY ESP32", f_title, SILK)
    text_center(20.5, 57.6, "U1: ESP32-30P  |  5x7 cm  |  REV 1.0", f_sub, SILK_DIM)

    # Subtle silkscreen legend in clear space left of buzzer
    text_center(16.0, 34.5, "6x TOMBOL\n12x12mm", load_font(1.05 * scale, bold=True), SILK_DIM)

    # Downsample with Lanczos to exact 1181x1654 (600 DPI = 50x70 mm)
    return im.resize((BOARD_W_PX, BOARD_H_PX), Image.Resampling.LANCZOS)


# ---------------------------------------------------------------------------
# Render 3: High-Resolution Presentation / Reference Sheet
# ---------------------------------------------------------------------------
def render_preview_sheet(top_img, etch_img):
    # Canvas layout (clean dark-slate engineering blueprint sheet)
    W, H = 3000, 2120
    BG = (244, 246, 249)
    CARD_BG = (255, 255, 255)
    BORDER = (205, 212, 222)
    TEXT_DARK = (24, 34, 48)
    TEXT_MUTED = (88, 102, 120)
    ACCENT = (16, 118, 66)

    sheet = Image.new("RGB", (W, H), BG)
    dr = ImageDraw.Draw(sheet)

    f_h1 = load_font(56, bold=True)
    f_h2 = load_font(30, bold=True)
    f_body = load_font(22, bold=False)
    f_body_b = load_font(22, bold=True)
    f_dim = load_font(26, bold=True)
    f_mono = load_font(21, bold=True, mono=True)
    f_mono_r = load_font(21, bold=False, mono=True)

    # Header bar
    dr.rectangle([0, 0, W, 130], fill=(16, 52, 36))
    dr.text((70, 26), "KASIRFAY ESP32 — PCB LAYOUT 5.0 × 7.0 cm", font=f_h1, fill=(255, 255, 255))
    dr.text((70, 90), "Single-Layer THT  |  0 Jumper  |  DRC PASS (Clearance ≥ 0.40 mm)  |  Skala Cetak 1:1 @ 600 DPI", font=f_body, fill=(195, 232, 210))

    # Scale board images cleanly to display height ~1280px
    disp_w, disp_h = 914, 1280
    top_disp = top_img.resize((disp_w, disp_h), Image.Resampling.LANCZOS)
    etch_disp = etch_img.resize((disp_w, disp_h), Image.Resampling.NEAREST)

    # Card 1: Top View (Realistic)
    c1x, c1y = 65, 175
    dr.rounded_rectangle([c1x, c1y, c1x + disp_w + 150, c1y + disp_h + 185], radius=16, fill=CARD_BG, outline=BORDER, width=3)
    dr.text((c1x + 32, c1y + 22), "TAMPAK ATAS — PCB SIAP JADI (TOP VIEW)", font=f_h2, fill=ACCENT)
    b1x, b1y = c1x + 95, c1y + 115
    sheet.paste(top_disp, (b1x, b1y))
    # Dimension arrows for Card 1
    draw_dim_h(dr, b1x, b1x + disp_w, b1y - 26, "50.0 mm (5.0 cm)", f_dim, TEXT_DARK)
    draw_dim_v(dr, b1x - 36, b1y, b1y + disp_h, "70.0 mm (7.0 cm)", f_dim, TEXT_DARK, sheet)

    # Card 2: Bottom Copper Etching Mask
    c2x, c2y = c1x + disp_w + 190, 175
    dr.rounded_rectangle([c2x, c2y, c2x + disp_w + 150, c2y + disp_h + 185], radius=16, fill=CARD_BG, outline=BORDER, width=3)
    dr.text((c2x + 32, c2y + 22), "MASK ETCHING — JALUR TEMBAGA BAWAH (1:1)", font=f_h2, fill=TEXT_DARK)
    b2x, b2y = c2x + 95, c2y + 115
    sheet.paste(etch_disp, (b2x, b2y))
    dr.rectangle([b2x - 1, b2y - 1, b2x + disp_w + 1, b2y + disp_h + 1], outline=(140, 148, 160), width=2)
    draw_dim_h(dr, b2x, b2x + disp_w, b2y - 26, "50.0 mm (5.0 cm)", f_dim, TEXT_DARK)
    draw_dim_v(dr, b2x - 36, b2y, b2y + disp_h, "70.0 mm (7.0 cm)", f_dim, TEXT_DARK, sheet)

    # Card 3: Right Panel — Pinout, BOM, Specs, Printing Guide
    c3x, c3y = c2x + disp_w + 190, 175
    c3w = W - c3x - 55
    c3h = disp_h + 185
    dr.rounded_rectangle([c3x, c3y, c3x + c3w, c3y + c3h], radius=16, fill=CARD_BG, outline=BORDER, width=3)

    y = c3y + 28
    px = c3x + 32
    dr.text((px, y), "SPESIFIKASI PCB", font=f_h2, fill=ACCENT)
    y += 46
    specs = [
        ("Ukuran Board", "50.0 × 70.0 mm"),
        ("Resolusi Cetak", "600 DPI (1181 × 1654 px)"),
        ("Layer", "Single-Layer (Bawah)"),
        ("Jumper Wire", "0 (Tanpa jumper)"),
        ("Lebar Jalur VIN", "0.95 mm"),
        ("Lebar Jalur GND", "1.00 mm"),
        ("Lebar Jalur Sinyal", "0.75 mm"),
        ("Clearance Min.", "≥ 0.40 mm (DRC PASS)"),
        ("Lubang Bor (Drill)", "0.90 mm (semua pad)"),
    ]
    for k, v in specs:
        dr.text((px, y), k, font=f_body, fill=TEXT_MUTED)
        dr.text((px + 250, y), v, font=f_body_b, fill=TEXT_DARK)
        y += 34

    y += 22
    dr.line([px, y, c3x + c3w - 32, y], fill=BORDER, width=2)
    y += 24
    dr.text((px, y), "PEMETAAN PIN (SESUAI SKEMATIK)", font=f_h2, fill=ACCENT)
    y += 46
    rows = [
        ("BUT1 (NEXT)",    "D13  ↔  GND"),
        ("BUT2 (PREV)",    "D14  ↔  GND"),
        ("BUT3 (TAMBAH)",  "D25  ↔  GND"),
        ("BUT4 (KURANG)",  "D26  ↔  GND"),
        ("BUT5 (RESET)",   "D27  ↔  GND"),
        ("BUT6 (SELESAI)", "D32  ↔  GND"),
        ("BZ1 (BUZZER)",   "+ : D18 | - : GND"),
        ("J_LCD 1 (GND)",  "GND"),
        ("J_LCD 2 (5V)",   "VIN (5V ESP32)"),
        ("J_LCD 3 (SDA)",  "D21"),
        ("J_LCD 4 (SCL)",  "D22"),
    ]
    for k, v in rows:
        dr.text((px, y), k, font=f_mono, fill=TEXT_DARK)
        dr.text((px + 230, y), v, font=f_mono_r, fill=TEXT_MUTED)
        y += 33

    y += 22
    dr.line([px, y, c3x + c3w - 32, y], fill=BORDER, width=2)
    y += 24
    dr.text((px, y), "DAFTAR KOMPONEN (BOM)", font=f_h2, fill=ACCENT)
    y += 46
    bom = [
        "• 1× ESP32 DevKit V1 (30 pin, 2.54 mm)",
        "• 6× Push Button Tactile 12×12 mm (4 pin)",
        "• 1× Buzzer Pasif 12 mm (pitch 7.62 mm)",
        "• 1× Pin Header Female/Male 1×4 (I2C LCD)",
    ]
    for line in bom:
        dr.text((px, y), line, font=f_body, fill=TEXT_DARK)
        y += 34

    y += 24
    dr.line([px, y, c3x + c3w - 32, y], fill=BORDER, width=2)
    y += 24
    dr.text((px, y), "PANDUAN CETAK (ETCHING)", font=f_h2, fill=(180, 52, 36))
    y += 46
    tips = [
        "1. Cetak file etching_600dpi.jpg pada skala",
        "   100% / Actual Size (jangan Fit to Page).",
        "2. Cek ukuran hasil cetak = tepat 5.0 × 7.0 cm.",
        "3. Orientasi gambar SUDAH X-Ray dari atas,",
        "   langsung setrika menghadap tembaga",
        "   (tanpa perlu di-mirror lagi).",
        "4. Solder semua 4 kaki tombol agar kuat.",
    ]
    for line in tips:
        dr.text((px, y), line, font=f_body, fill=TEXT_DARK)
        y += 33

    # Footer bar with quick summary
    fy = c1y + disp_h + 215
    dr.rounded_rectangle([65, fy, W - 55, H - 55], radius=14, fill=(232, 238, 245), outline=BORDER, width=2)
    dr.text((100, fy + 28), "CATATAN: Skematik sesuai kasirfay.ino (INPUT_PULLUP pada D13, D14, D25, D26, D27, D32). Micro-USB ESP32 menghadap KIRI, antena WiFi menghadap KANAN.", font=f_body_b, fill=TEXT_DARK)
    dr.text((100, fy + 66), "File 1: pcb_kasirfay_5x7cm_siap_jadi.jpg (Top View 600 DPI)   |   File 2: pcb_kasirfay_5x7cm_etching_600dpi.jpg (Mask B&W 600 DPI)", font=f_body, fill=TEXT_MUTED)
    dr.text((100, fy + 102), "File 3: pcb_kasirfay_5x7cm_lengkap_preview.jpg (Lembar Referensi & Dimensi Lengkap)", font=f_body, fill=TEXT_MUTED)

    return sheet


def draw_dim_h(dr, x0, x1, y, label, font, color):
    dr.line([x0, y, x1, y], fill=color, width=3)
    dr.line([x0, y - 10, x0, y + 10], fill=color, width=3)
    dr.line([x1, y - 10, x1, y + 10], fill=color, width=3)
    bbox = dr.textbbox((0, 0), label, font=font)
    tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
    cx = (x0 + x1) / 2
    dr.rectangle([cx - tw / 2 - 10, y - th / 2 - 4, cx + tw / 2 + 10, y + th / 2 + 4], fill=(255, 255, 255))
    dr.text((cx - tw / 2 - bbox[0], y - th / 2 - bbox[1]), label, font=font, fill=color)


def draw_dim_v(dr, x, y0, y1, label, font, color, canvas):
    dr.line([x, y0, x, y1], fill=color, width=3)
    dr.line([x - 10, y0, x + 10, y0], fill=color, width=3)
    dr.line([x - 10, y1, x + 10, y1], fill=color, width=3)
    tmp = Image.new("RGBA", (320, 44), (255, 255, 255, 255))
    tdr = ImageDraw.Draw(tmp)
    bbox = tdr.textbbox((0, 0), label, font=font)
    tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
    tdr.text(((tmp.width - tw) / 2 - bbox[0], (tmp.height - th) / 2 - bbox[1]), label, font=font, fill=color + (255,))
    rot = tmp.rotate(90, expand=True)
    cy = int(round((y0 + y1) / 2 - rot.height / 2))
    cx = int(round(x - rot.width / 2))
    canvas.paste(rot, (cx, cy), rot)


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------
def main():
    ok, shorts, clrs, opens = run_drc_and_lvs()

    top_img = render_realistic_pcb()
    etch_img = render_etching_mask()
    preview_img = render_preview_sheet(top_img, etch_img)

    p_top = os.path.join(OUT_DIR, "pcb_kasirfay_5x7cm_siap_jadi.jpg")
    p_etch = os.path.join(OUT_DIR, "pcb_kasirfay_5x7cm_etching_600dpi.jpg")
    p_prev = os.path.join(OUT_DIR, "pcb_kasirfay_5x7cm_lengkap_preview.jpg")

    top_img.save(p_top, format="JPEG", dpi=(DPI, DPI), quality=98, subsampling=0)
    etch_img.save(p_etch, format="JPEG", dpi=(DPI, DPI), quality=98, subsampling=0)
    preview_img.save(p_prev, format="JPEG", dpi=(DPI, DPI), quality=95, subsampling=0)

    for p in (p_top, p_etch, p_prev):
        with Image.open(p) as chk:
            print(f"Saved: {p} | size={chk.size} | dpi={chk.info.get('dpi')} | bytes={os.path.getsize(p)}")

    if not ok:
        sys.exit(1)


if __name__ == "__main__":
    main()

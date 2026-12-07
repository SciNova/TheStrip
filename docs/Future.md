## Future


### Rings

| ID | SKU | LEDs | LED Size |
|----|-------|------|----------|
| 0x30 | StripRing | 24 | 5 mm |
| 0x31 | StripRing64 | 64 | 5 mm |

### Sticks

| ID | SKU | LEDs | LED Size |
|----|-------|------|----------|
| 0x40 | StripStick | 60 | 2 mm |
| 0x41 | StripStickMini120 | 120 | 1 mm |

### Panels

| ID | SKU | LEDs | LED Size |
|----|-------|------|----------|
| 0xE0 | StripPanel | 8×8 | 5 mm |
| 0xE1 | StripPanel32x8 | 32×8 | 5 mm |
| 0xE2 | StripPanelMini64x32 | 64×32 | 3 mm |

#### Fans

| ID | SKU | LEDs | LED Size |
|----|-------|------|----------|
| 0xF0 | StripFan | 120 | 5 mm |
| 0xF1 | StripFan60 | 60 | 5 mm |
| 0xF2 | StripFanMini | 120 | 3 mm |
| 0xF3 | StripFanMini60 | 60 | 3 mm |


### Other pads

#### PX
![PX](svg/PX.svg)

#### PY
![PY](svg/PY.svg)

#### PZ
![PZ](svg/PZ.svg)

#### Expansion slots

The top face of the controller contains magnetic snap‑in expansion slots. All slots are covered by blank plates when not in use.

##### Control Slot

Accepts control panels for physical input.

##### Display Slot

Accepts narrow LED display modules.

| SKU | LEDs | LED Size |
|-----|------|----------|
| OneLedDisplay | 1 | 5 mm |
| FourLedsDisplay | 4 | 5 mm |
| Strip60Display | 60 | 2 mm |
| Strip120MiniDisplay | 120 | 1 mm |

One Led Display:

<svg xmlns="http://www.w3.org/2000/svg" width="120mm" height="5mm" viewBox="0 0 120 5">
	<rect x="0" y="0" width="120" height="5" fill="#228B22" />
	<rect x="58" y="0" width="4" height="5" fill="#FFFFFF" />
	<circle cx="60" cy="2.5" r="2.1" fill="#C0C0C0" />
	<rect x="58" y="0.583" width="0.8" height="0.5" fill="#999999" />
	<rect x="58" y="3.917" width="0.8" height="0.5" fill="#999999" />
	<rect x="61.2" y="0.583" width="0.8" height="0.5" fill="#999999" />
	<rect x="61.2" y="3.917" width="0.8" height="0.5" fill="#999999" />
</svg>

Four Led Display:

<svg xmlns="http://www.w3.org/2000/svg" width="120mm" height="5mm" viewBox="0 0 120 5">
	<defs>
		<g id="led5mm">
			<rect x="0.5" y="0" width="4" height="5" fill="#FFFFFF" />
			<circle cx="2.5" cy="2.5" r="2.1" fill="#C0C0C0" />
			<rect x="0.5" y="0.583" width="0.8" height="0.5" fill="#999999" />
			<rect x="0.5" y="3.917" width="0.8" height="0.5" fill="#999999" />
			<rect x="3.7" y="0.583" width="0.8" height="0.5" fill="#999999" />
			<rect x="3.7" y="3.917" width="0.8" height="0.5" fill="#999999" />
		</g>
	</defs>
	<rect x="0" y="0" width="120" height="5" fill="#228B22" />
	<use href="#led5mm" x="50" y="0" />
	<use href="#led5mm" x="55" y="0" />
	<use href="#led5mm" x="60" y="0" />
	<use href="#led5mm" x="65" y="0" />
</svg>

### Strip60 Display
<svg xmlns="http://www.w3.org/2000/svg" width="120mm" height="5mm" viewBox="0 0 120 5">
	<defs>
		<g id="led2mm">
			<rect x="0" y="0" width="2" height="2" fill="#FFFFFF" />
			<circle cx="1" cy="1" r="0.84" fill="#C0C0C0" />
		</g>
	</defs>
	<rect x="0" y="0" width="120" height="5" fill="#228B22" />
	<use href="#led2mm" x="0" y="1.5" />
	<use href="#led2mm" x="2" y="1.5" />
	<use href="#led2mm" x="4" y="1.5" />
	<use href="#led2mm" x="6" y="1.5" />
	<use href="#led2mm" x="8" y="1.5" />
	<use href="#led2mm" x="10" y="1.5" />
	<use href="#led2mm" x="12" y="1.5" />
	<use href="#led2mm" x="14" y="1.5" />
	<use href="#led2mm" x="16" y="1.5" />
	<use href="#led2mm" x="18" y="1.5" />
	<use href="#led2mm" x="20" y="1.5" />
	<use href="#led2mm" x="22" y="1.5" />
	<use href="#led2mm" x="24" y="1.5" />
	<use href="#led2mm" x="26" y="1.5" />
	<use href="#led2mm" x="28" y="1.5" />
	<use href="#led2mm" x="30" y="1.5" />
	<use href="#led2mm" x="32" y="1.5" />
	<use href="#led2mm" x="34" y="1.5" />
	<use href="#led2mm" x="36" y="1.5" />
	<use href="#led2mm" x="38" y="1.5" />
	<use href="#led2mm" x="40" y="1.5" />
	<use href="#led2mm" x="42" y="1.5" />
	<use href="#led2mm" x="44" y="1.5" />
	<use href="#led2mm" x="46" y="1.5" />
	<use href="#led2mm" x="48" y="1.5" />
	<use href="#led2mm" x="50" y="1.5" />
	<use href="#led2mm" x="52" y="1.5" />
	<use href="#led2mm" x="54" y="1.5" />
	<use href="#led2mm" x="56" y="1.5" />
	<use href="#led2mm" x="58" y="1.5" />
	<use href="#led2mm" x="60" y="1.5" />
	<use href="#led2mm" x="62" y="1.5" />
	<use href="#led2mm" x="64" y="1.5" />
	<use href="#led2mm" x="66" y="1.5" />
	<use href="#led2mm" x="68" y="1.5" />
	<use href="#led2mm" x="70" y="1.5" />
	<use href="#led2mm" x="72" y="1.5" />
	<use href="#led2mm" x="74" y="1.5" />
	<use href="#led2mm" x="76" y="1.5" />
	<use href="#led2mm" x="78" y="1.5" />
	<use href="#led2mm" x="80" y="1.5" />
	<use href="#led2mm" x="82" y="1.5" />
	<use href="#led2mm" x="84" y="1.5" />
	<use href="#led2mm" x="86" y="1.5" />
	<use href="#led2mm" x="88" y="1.5" />
	<use href="#led2mm" x="90" y="1.5" />
	<use href="#led2mm" x="92" y="1.5" />
	<use href="#led2mm" x="94" y="1.5" />
	<use href="#led2mm" x="96" y="1.5" />
	<use href="#led2mm" x="98" y="1.5" />
	<use href="#led2mm" x="100" y="1.5" />
	<use href="#led2mm" x="102" y="1.5" />
	<use href="#led2mm" x="104" y="1.5" />
	<use href="#led2mm" x="106" y="1.5" />
	<use href="#led2mm" x="108" y="1.5" />
	<use href="#led2mm" x="110" y="1.5" />
	<use href="#led2mm" x="112" y="1.5" />
	<use href="#led2mm" x="114" y="1.5" />
	<use href="#led2mm" x="116" y="1.5" />
	<use href="#led2mm" x="118" y="1.5" />
</svg>

### Strip120Mini Display
<svg xmlns="http://www.w3.org/2000/svg" width="120mm" height="5mm" viewBox="0 0 120 5">
  <defs>
    <g id="led1mm">
      <rect width="1" height="1" fill="#FFFFFF" />
      <circle cx="0.5" cy="0.5" r="0.4" fill="#C0C0C0" />
    </g>
  </defs>
  <rect width="120" height="5" fill="#228B22" />
  <use href="#led1mm" x="0" y="2.0" />
  <use href="#led1mm" x="1" y="2.0" />
  <use href="#led1mm" x="2" y="2.0" />
  <use href="#led1mm" x="3" y="2.0" />
  <use href="#led1mm" x="4" y="2.0" />
  <use href="#led1mm" x="5" y="2.0" />
  <use href="#led1mm" x="6" y="2.0" />
  <use href="#led1mm" x="7" y="2.0" />
  <use href="#led1mm" x="8" y="2.0" />
  <use href="#led1mm" x="9" y="2.0" />
  <use href="#led1mm" x="10" y="2.0" />
  <use href="#led1mm" x="11" y="2.0" />
  <use href="#led1mm" x="12" y="2.0" />
  <use href="#led1mm" x="13" y="2.0" />
  <use href="#led1mm" x="14" y="2.0" />
  <use href="#led1mm" x="15" y="2.0" />
  <use href="#led1mm" x="16" y="2.0" />
  <use href="#led1mm" x="17" y="2.0" />
  <use href="#led1mm" x="18" y="2.0" />
  <use href="#led1mm" x="19" y="2.0" />
  <use href="#led1mm" x="20" y="2.0" />
  <use href="#led1mm" x="21" y="2.0" />
  <use href="#led1mm" x="22" y="2.0" />
  <use href="#led1mm" x="23" y="2.0" />
  <use href="#led1mm" x="24" y="2.0" />
  <use href="#led1mm" x="25" y="2.0" />
  <use href="#led1mm" x="26" y="2.0" />
  <use href="#led1mm" x="27" y="2.0" />
  <use href="#led1mm" x="28" y="2.0" />
  <use href="#led1mm" x="29" y="2.0" />
  <use href="#led1mm" x="30" y="2.0" />
  <use href="#led1mm" x="31" y="2.0" />
  <use href="#led1mm" x="32" y="2.0" />
  <use href="#led1mm" x="33" y="2.0" />
  <use href="#led1mm" x="34" y="2.0" />
  <use href="#led1mm" x="35" y="2.0" />
  <use href="#led1mm" x="36" y="2.0" />
  <use href="#led1mm" x="37" y="2.0" />
  <use href="#led1mm" x="38" y="2.0" />
  <use href="#led1mm" x="39" y="2.0" />
  <use href="#led1mm" x="40" y="2.0" />
  <use href="#led1mm" x="41" y="2.0" />
  <use href="#led1mm" x="42" y="2.0" />
  <use href="#led1mm" x="43" y="2.0" />
  <use href="#led1mm" x="44" y="2.0" />
  <use href="#led1mm" x="45" y="2.0" />
  <use href="#led1mm" x="46" y="2.0" />
  <use href="#led1mm" x="47" y="2.0" />
  <use href="#led1mm" x="48" y="2.0" />
  <use href="#led1mm" x="49" y="2.0" />
  <use href="#led1mm" x="50" y="2.0" />
  <use href="#led1mm" x="51" y="2.0" />
  <use href="#led1mm" x="52" y="2.0" />
  <use href="#led1mm" x="53" y="2.0" />
  <use href="#led1mm" x="54" y="2.0" />
  <use href="#led1mm" x="55" y="2.0" />
  <use href="#led1mm" x="56" y="2.0" />
  <use href="#led1mm" x="57" y="2.0" />
  <use href="#led1mm" x="58" y="2.0" />
  <use href="#led1mm" x="59" y="2.0" />
  <use href="#led1mm" x="60" y="2.0" />
  <use href="#led1mm" x="61" y="2.0" />
  <use href="#led1mm" x="62" y="2.0" />
  <use href="#led1mm" x="63" y="2.0" />
  <use href="#led1mm" x="64" y="2.0" />
  <use href="#led1mm" x="65" y="2.0" />
  <use href="#led1mm" x="66" y="2.0" />
  <use href="#led1mm" x="67" y="2.0" />
  <use href="#led1mm" x="68" y="2.0" />
  <use href="#led1mm" x="69" y="2.0" />
  <use href="#led1mm" x="70" y="2.0" />
  <use href="#led1mm" x="71" y="2.0" />
  <use href="#led1mm" x="72" y="2.0" />
  <use href="#led1mm" x="73" y="2.0" />
  <use href="#led1mm" x="74" y="2.0" />
  <use href="#led1mm" x="75" y="2.0" />
  <use href="#led1mm" x="76" y="2.0" />
  <use href="#led1mm" x="77" y="2.0" />
  <use href="#led1mm" x="78" y="2.0" />
  <use href="#led1mm" x="79" y="2.0" />
  <use href="#led1mm" x="80" y="2.0" />
  <use href="#led1mm" x="81" y="2.0" />
  <use href="#led1mm" x="82" y="2.0" />
  <use href="#led1mm" x="83" y="2.0" />
  <use href="#led1mm" x="84" y="2.0" />
  <use href="#led1mm" x="85" y="2.0" />
  <use href="#led1mm" x="86" y="2.0" />
  <use href="#led1mm" x="87" y="2.0" />
  <use href="#led1mm" x="88" y="2.0" />
  <use href="#led1mm" x="89" y="2.0" />
  <use href="#led1mm" x="90" y="2.0" />
  <use href="#led1mm" x="91" y="2.0" />
  <use href="#led1mm" x="92" y="2.0" />
  <use href="#led1mm" x="93" y="2.0" />
  <use href="#led1mm" x="94" y="2.0" />
  <use href="#led1mm" x="95" y="2.0" />
  <use href="#led1mm" x="96" y="2.0" />
  <use href="#led1mm" x="97" y="2.0" />
  <use href="#led1mm" x="98" y="2.0" />
  <use href="#led1mm" x="99" y="2.0" />
  <use href="#led1mm" x="100" y="2.0" />
  <use href="#led1mm" x="101" y="2.0" />
  <use href="#led1mm" x="102" y="2.0" />
  <use href="#led1mm" x="103" y="2.0" />
  <use href="#led1mm" x="104" y="2.0" />
  <use href="#led1mm" x="105" y="2.0" />
  <use href="#led1mm" x="106" y="2.0" />
  <use href="#led1mm" x="107" y="2.0" />
  <use href="#led1mm" x="108" y="2.0" />
  <use href="#led1mm" x="109" y="2.0" />
  <use href="#led1mm" x="110" y="2.0" />
  <use href="#led1mm" x="111" y="2.0" />
  <use href="#led1mm" x="112" y="2.0" />
  <use href="#led1mm" x="113" y="2.0" />
  <use href="#led1mm" x="114" y="2.0" />
  <use href="#led1mm" x="115" y="2.0" />
  <use href="#led1mm" x="116" y="2.0" />
  <use href="#led1mm" x="117" y="2.0" />
  <use href="#led1mm" x="118" y="2.0" />
  <use href="#led1mm" x="119" y="2.0" />
</svg>


### Accessory Slots

Accepts accessory modules for sensors, screens, and alternative displays. A module occupies one slot; wide modules span both.

| SKU | Description |
|-----|-----------------|
| RingDisplayModule | LED ring (NeoPixel) |
| ScreenModule | TFT/OLED display (single slot) |
| RoundScreenModule | Round TFT/OLED display (single slot) |
| WideScreenModule | Wide TFT/OLED display (spans both middle slots) |
| MotionModule | Accelerometer, gyroscope, magnetometer |
| NavigationModule | Accelerometer, gyroscope, magnetometer, GPS, barometric pressure sensor |
| EnvironmentModule | Temperature, humidity, barometric pressure sensors |
| ProximityModule | Time‑of‑flight / proximity sensor |















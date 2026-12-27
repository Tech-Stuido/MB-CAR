# Wiring and power — V2 (removable connectors)

Match printed pin labels, not physical orientation. Disconnect all power before wiring.

| TB6612FNG | Arduino / other connection |
|---|---|
| PWMA | 5 |
| AIN1 | 2 |
| AIN2 | 3 |
| PWMB | 6 |
| BIN1 | 4 |
| BIN2 | 7 |
| STBY | 8 |
| VCC | Arduino 5V via logic breadboard |
| VM | USB-C breakout VBUS (verified 5V) |
| GND | Common ground |
| AO1 / AO2 | Left red / black |
| BO1 / BO2 | Right red / black |

HC-SR04: VCC to Arduino 5V; GND to common ground; TRIG to 9; ECHO to 10. No divider needed for the standard 5V Uno.

## Mini breadboards
Board 1: driver across center gap if compatible; signals and logic connections only. Board 2: separate connected five-hole groups for logic 5V and common GND. Example labels (not Arduino pin names):

| Hole | Wire |
|---|---|
| A1 | Arduino 5V |
| B1 | Driver VCC |
| C1 | Sensor VCC |
| A2 | Arduino GND |
| B2 | Driver GND |
| C2 | Sensor GND |

A1–E1 share one strip; A2–E2 share another. Verify continuity with power off. Do not connect row 1 and row 2. Arduino A2 is an analog input, not ground. If extra ground holes are needed, bridge another strip with a jumper. Use one verified common driver GND connection for logic reference and a separate direct rated motor return.

## USB-C breakout and power
VBUS directly to VM; GND directly to driver motor ground. Leave D+, D-, CC1 and CC2 unused externally if the breakout already has suitable CC pull-down resistors. Verify 5V output and current rating before use. Do not assume the breakout is rated for 3A. Avoid routing motor supply and motor outputs through ordinary breadboard contacts; use rated connectors/wires. Do not tie USB-C VBUS to Arduino 5V while USB is attached. Both supplies share ground, not their positive rails.

For bench tests, power Arduino from computer USB and motors from power bank. For portable use, a power bank with two appropriate 5V USB outputs can power both via separate cables if combined current is supported; otherwise use separate supplies with common ground. Disconnect computer USB before changing Arduino power. A 3A rating is available current, not forced current. Check actual motor stall current and driver thermal limits. Do not feed 7.4V or 9V directly to 3–6V motors or drop motor voltage with a resistor. Use only low-voltage DC adapters, never mains wiring.

## Test order
Board test, distance test, one motor at a time, forward test with wheels raised, then supervised obstacle experiments. Keep motor power cutoff accessible. If resets occur, check voltage sag and use separate supplies if needed.

## Removable wiring upgrade
Have an adult inspect the pads and solder 2.54 mm male headers where appropriate. Use snug female-to-male jumpers for the seven Arduino control signals and low-current logic connections. Use rated direct connectors (such as suitable screw terminals) and wires for VM, motor ground and AO1/AO2/BO1/BO2; do not carry motor current through mini breadboard contacts or ordinary signal jumpers. Secure bundles to the chassis with zip ties and leave slack at the connectors. Verify continuity and absence of shorts with power disconnected, then repeat the individual motor and sensor tests with wheels lifted. The existing firmware pin mapping and mirrored right motor correction are unchanged. This revised mechanical connection arrangement has not yet been physically tested.

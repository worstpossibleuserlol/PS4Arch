# Controller navigation contract

Default DualShock 4 / DualSense-style mapping proposal:

| Input | Action |
|---|---|
| D-pad / left stick | Move focus between controls |
| Cross | Activate focused control |
| Circle | Back / close current dialog |
| Options | Open contextual actions |
| L1 / R1 | Switch top-level tabs where tabs are shown |
| Touchpad | Optional pointer mode only; never required |

Rules:
- Every primary action must be reachable without a keyboard or mouse.
- Focus must remain visible at TV viewing distance.
- Dialogs must trap focus until confirmed or dismissed.
- Destructive actions must use a separate confirmation screen.
- The PS button remains reserved for the system-level PS4 menu.
- Do not intercept system-reserved controls unless the platform API explicitly permits it.

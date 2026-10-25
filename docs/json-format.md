# JSON record format

One record is one result from a rotate-to-zero run (#14). The ESP32 builds it and uploads it to S3 (#12). If WiFi is down, it saves the record and uploads it later, so the record has to make sense on its own.

**Status: proposal.** Field names and units are open for comments on the PR until the team agrees.

## Fields

| Field | Type | Units / format | Meaning |
|---|---|---|---|
| `schema_version` | integer | | Version of this format. Starts at `1`. Goes up if fields change, so old and new records can be told apart |
| `time_utc` | string | ISO 8601 UTC, like `2026-10-25T18:30:00Z` | When both sensors read equal (rotate to zero finished). Comes from NTP (#11) |
| `tower_id` | string | | Which tower the tool is clipped to. Entered by the technician |
| `latitude_deg` | number | decimal degrees, north is positive | Where the tower is |
| `longitude_deg` | number | decimal degrees, east is positive (Dallas is negative) | Where the tower is |
| `panel_angle_deg` | number or `null` | degrees | Panel angle when both sensors read equal |
| `sun_angle_deg` | number or `null` | degrees | Angle the panel should be at, computed from latitude, longitude, and time (#5) |
| `offset_deg` | number or `null` | degrees | `panel_angle_deg - sun_angle_deg`. How far off the tracker's home position is |
| `status` | string | see below | Whether the result can be trusted |
| `sensor_a_raw` | integer | ADC counts, 0 to 4095 | Sensor A (west) reading at the end of the run |
| `sensor_b_raw` | integer | ADC counts, 0 to 4095 | Sensor B (east) reading at the end of the run |

### Rules

- All angles use the same convention as the sun position code (#5): `0` means the panel is flat, and the sign matches pvlib's single-axis tracker rotation angle
- Angles are rounded to 2 decimal places. Latitude and longitude are rounded to 5 (about 1 m)
- If `status` is not `OK`, the three angle fields are `null`. A record with no angle is still uploaded so Janta can see the attempt failed and why
- Field names use `snake_case` and include the unit when there is one (`_deg`, `_utc`, `_raw`)

### Status values

| Status | Meaning |
|---|---|
| `OK` | Rotate to zero finished and the angles are valid |
| `TOO_DARK` | Not enough light (#3) |
| `SATURATED` | A sensor was at the top of the ADC range (#3) |
| `OUT_OF_RANGE` | The ratio was outside the calibration table (#4) |
| `NO_ZERO_FOUND` | Hit the max number of steps without reaching zero (#14) |

These should match the status names the firmware prints over serial (#8), so one list can be shared.

## Example records

The values below are made up to show the format. They are not test results.

A good result:

```json
{
  "schema_version": 1,
  "time_utc": "2026-10-25T18:30:00Z",
  "tower_id": "TEST-PANEL-1",
  "latitude_deg": 32.98583,
  "longitude_deg": -96.75006,
  "panel_angle_deg": 12.40,
  "sun_angle_deg": 14.10,
  "offset_deg": -1.70,
  "status": "OK",
  "sensor_a_raw": 2041,
  "sensor_b_raw": 2038
}
```

A failed run (cloud passed over):

```json
{
  "schema_version": 1,
  "time_utc": "2026-10-25T18:42:10Z",
  "tower_id": "TEST-PANEL-1",
  "latitude_deg": 32.98583,
  "longitude_deg": -96.75006,
  "panel_angle_deg": null,
  "sun_angle_deg": null,
  "offset_deg": null,
  "status": "TOO_DARK",
  "sensor_a_raw": 150,
  "sensor_b_raw": 162
}
```

## Open questions

- Does Janta want any other fields, like a device ID (the ESP32's MAC address) or the firmware version?
- Should the offset be `panel - sun` (as above) or `sun - panel`? It only flips the sign, but Janta should know which one it is
- One record per S3 file, or many records per file? That is up to the upload method in #12

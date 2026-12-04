import assert from "node:assert/strict";
import { CompatibilityStatus, queryCompatibility } from "./dist/index.js";

const result = queryCompatibility("CUH-1000A", "14.00", "aeolia");
assert.equal(result.status, CompatibilityStatus.Untested);
assert.equal(result.safeToLaunch, false);
assert.ok(result.headline.length > 0);

console.log("All PS4Arch TypeScript binding tests passed.");

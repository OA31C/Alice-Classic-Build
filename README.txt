ZOMBIE MP TEST 2 — CLASSIC POPULATION SOURCE PORT (UNCOMPILED DRAFT)
==================================================================
This is a SOURCE OVERLAY + optional GitHub Actions Windows build definition,
not a game patch or verified executable. Do not copy this ZIP into Victoria II.

Inputs:
- ZombieFreak115/Project-Alice commit 42adaf79c0115e261a87fa5f08e2dff28ad24bc4
- Official Project Alice 1.3.0 commit 2ab79b171fbef5913eed7c901939da7e5d2ed1b8
- Carlos-OEduardo/Project-Alice vanilla-windows source archive commit
  5444ef1945266b7a2e490592aa4380162f51c301 (branch head supplied by user).

Four source files only. Legacy classic population tab restored from the
user-supplied mod source. The supplied mod's unrelated gameplay, notification,
map, input and rendering changes are intentionally excluded. The mod's old
individual POP details implementation is excluded; the source candidate invokes
Zombie's native POP-details/POP-budget instead when selecting a POP. The
missing national-focus API is replaced by Zombie's existing eligibility check.
The obsolete profession-growth tooltip estimate is removed (not fabricated).
Population tab falls back to native demographics if required legacy GUI
definition names are absent. All world simulation, budget and logistics
implementation files remain as in Zombie's pinned commit.

The workflow is adapted from the Zombie release's original Windows workflow.
It checks out the exact base commit and compiles one selected CPU target.
The source overlay must be at the repository root, alongside .github/workflows.
Use with a GitHub repository you own or control; do not overwrite other work.
Trigger Build experimental Zombie population port manually from Actions.
The workflow has not been run; additional changes may be needed to compile.
Windows CI cannot test a live game or validate scenario/graphics compatibility.
The environment where this candidate was generated has no Windows build
toolchain. No new executable has been built or supplied.

If a CI build succeeds, test only on a separate fresh Zombie installation
with the known-working trade patch and unmodified original Zombie assets
(not the prior population/budget diagnostic). Preserve all original executables
and saves for rollback. The executable must match the CPU target the launcher
actually selects. Treat the result as experimental until tested.
GPLv3 license and original attributions apply. Project Alice contributors,
ZombieFreak115, Carlos-OEduardo.

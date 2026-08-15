#pragma once

void initControls();

// Each of these is edge-triggered and consumed once per call: it
// returns true at most once per physical press, regardless of how
// often the function is polled — with one exception: rotateUpPressed()
// and rotateDownPressed() auto-repeat while held (after an initial
// delay), so holding the dial keeps advancing the value like a held
// keyboard key, rather than requiring separate discrete presses.
bool rotateUpPressed();
bool rotateDownPressed();
bool rotateConfPressed();
bool menuButtonPressed();
bool exitButtonPressed();

// Fires once per physical hold, when EXIT has been held continuously
// past a long-press threshold (~800ms) — independent of, and in
// addition to, exitButtonPressed() (which already fired on the press
// edge, before it's known whether the hold will turn out to be long).
// Used in Mode::CLOCK to toggle the wake-up light as a night light.
bool exitButtonLongPressed();

// Fires once on release, but ONLY if that hold never reached the
// long-press threshold above (i.e. mutually exclusive with
// exitButtonLongPressed() for the same physical press) — used in
// Mode::CLOCK to trigger the frontlight on a plain short tap. Waiting
// for release (rather than firing on the press edge, like
// exitButtonPressed() does) is what makes a short tap and a long hold
// never both fire for the same press.
bool exitButtonShortReleased();

// Valid only right after rotateUpPressed()/rotateDownPressed() just
// returned true: was that specific step a "fast" one (sustained
// rotate-switch hold, or a quickly-turned encoder detent)? Lets a
// caller pick a coarse vs. fine step size — see main.cpp's alarm-time
// editing for the intended use.
bool rotateStepWasFast();

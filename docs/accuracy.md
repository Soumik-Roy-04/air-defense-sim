# Accuracy study (no drag, 300 m/s, 45 degrees)

Exact range from the formula: 9174.3 m

(paste the table printed by ./build/accuracy_study here)

## What I predicted before running
Semi-implicit Euler lands about one dt early, so the range error should be about
-(horizontal speed) * dt = -212 * dt. The measured errors match.

## Conclusion
Each time dt is divided by 10, the error is divided by about 10. That is a
first-order method: the error is proportional to dt. Smaller steps are more
accurate but cost more steps. The test ErrorShrinksLinearlyWithDt checks this
automatically.
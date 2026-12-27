# The Kernal in Six Languages

21 Dec 2026

*Or: what we learned before we knew what we were doing.*

## Let's be like NetBSD

NetBSD has a motto: *"Of course it runs NetBSD."* It runs on servers, on old workstations, on game consoles, and famously on a toaster. Not because someone wrote a version for each of them, but because almost all of it is written once, and only a thin layer knows what machine it is standing on.

We wanted that. The same core on a microcontroller, in a browser, on a laptop, in Python. At the time we had the opposite: one API in three languages, kept in sync by hand, and it had already drifted. The documentation described a system that no longer existed, in three slightly different ways.

So we said: let's be like NetBSD. One core, written once, in plain C, and every other version translated from it, not rewritten. We didn't know yet what that meant. We just liked the sound of it.

## Then let's do it in everything

The first translations, to JavaScript and Python, went well. Too well. If it worked in three languages, why not in six more? So we wrote the Kernal again in C++, Haxe, Go, Rust, Perl and BASIC.

Every one of them had a problem with our code, and every problem was different.

One language wouldn't let a thing and its action share a name. Another decides who may see a name by whether its first letter is a capital. Another wouldn't let us change a global variable without signing a waiver first. One had no idea what a 32-bit number is. BASIC can't round up. And the plainest words we had chosen, *loop*, *time* and *stop*, each turned out to belong to somebody else.

None of it was about what the code did. All of it was about how the code was spelled.

## Fix the original, never the port

This is where we almost went wrong. The easy fix is to patch each port: rename the clashing thing in C++, work around it in Haxe, leave a note. Do that a few times and we have nine programs that used to be one.

So we made a rule. When a language objects, we fix the original, and every version gets the fix. When C++ refused a name, we renamed it in C, and the C++ was a plain translation again. A translation that needs a human decision isn't a translation. It's a fork.

Once we held to that, the walls stopped being walls. Each one was a word to change or a habit to drop, once, for everyone.

## The contract

NetBSD splits its code in two: the part that is the same on every machine, and the part that has to know which machine it's on. The second part is kept as small as possible, and everything else is written against it.

We went looking for our second part, expecting a list. It turned out to be a clock and a front door. A platform tells the Kernal what time it is, and it calls the Kernal to start. Everything else, the loop, the timing, the decision of what happens next, is the same code everywhere.

A laptop reads the system clock. Node and Python read theirs. A browser page reads its own, the browser's audio thread reads the time of the sound it is playing, WebAssembly asks the browser, and an Arduino sketch asks the chip. Seven platforms, each a few lines long. The three we could run that day ran at exactly 44,100 steps a second, the same number, from the same code.

The list grew a little later: a random number, a way to show the pixels, a way to read the buttons. It's still short enough to read in one breath.

## The quirks

Spelling was the easy part. Numbers were harder, because every language agrees on what a number looks like and quietly disagrees on what it does.

Our first timing used whole numbers, and whole-number division throws away the fraction. A second divided by 44,100 is 22.67 microseconds; divided in whole numbers, it's 22, and suddenly our audio ran at 45,454 steps a second. We fixed it once, in the original, and every version got the fix.

Then floats. The microcontroller uses 32-bit floats, because that's what its hardware does quickly. JavaScript and Python use 64-bit floats, because that's all they have. The same formula, in the same order, gives the same answer almost always. In about three moments out of a hundred, a time that falls almost exactly halfway lands one microsecond to the other side.

We briefly made JavaScript and Python pretend to be worse at maths, to match. Then we stopped. Every moment is rounded to a microsecond anyway, so a moment one slot early is still on time. Now we compare how many moments happen in a second, not exactly when each one falls. Every version agrees on that.

## What we learned

We didn't know what we were doing. We had a motto and a lot of enthusiasm, and six languages taught us the rest.

Portability isn't writing code for every machine. It's writing as little as possible for each one, and being strict about where that line is.

A translation stays a translation only if nobody ever edits it. The moment one version gets a special case, there are two programs.

Most of what breaks is spelling, and spelling is cheap to fix once and expensive to fix nine times.

And the words matter more than they seem. *Loop*, *time* and *stop* were taken in at least one language each, and we only found out because we tried them all. Every name we chose after that was checked against every language first.

The six ports are gone. We deleted them the same day; they were never meant to be maintained. What they taught us stayed in the original, which is the only place anything should stay.

## Addendum

Hey, it's us again, from the future. Just so you know, we also (tentatively) tested it in Fortran, COBOL, Haskell, C#, Forth, Lisp and awk.

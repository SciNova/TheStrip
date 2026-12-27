# Jazz Programming

25 Dec 2026

*For those of us who didn't get the joke.*


**YAGNI:** You aren't gonna need it.  
**Murphy:** You definitely *will*—just not the way you built it.


## Every word means a million things

We make software that makes sound. Suppose we want to make a sound. We need to name it. We reach for a word.

Sound is the first word we reach for, and it is the last one we should use. A sound is the timbre — “a warm sound.” It is the act — “the sound of the bell.” It is the mixed output — “turn down the sound.” It is a sample — “load the sound.” It is the domain itself — “sound design.” The word is not a name. It is a category with a million members.

Voice is next. In a synth, a voice is one note playing: an oscillator, an envelope, a filter. In MIDI, a voice is a channel. In a choir, a voice is a part. In a mix, the voice is the singer. We cannot tell which one we mean without a sentence of context, and the sentence is longer than the code.

Timbre is almost right, and that is the problem. Timbre is the color of a sound, not the sound. We can change a timbre. We cannot play one.

Patch is the slang. A patch is a synth voice — a set of parameters that makes a sound. A patch is also a code diff. A patch is also a cable routing. The word is used in three rooms of the same building, and nobody in any room knows what the other rooms mean.

Program is worse. In MIDI, a program is a number that selects an instrument. In software, a program is an executable. The MIDI program is not the instrument; it is a pointer to one. The software program is not a pointer; it is the thing. The word points in two opposite directions.

Instrument is the thing that makes the sound, which is not the sound. It is also a plugin, a preset, a sample library, a synth engine, and a physical object. When we say “instrument,” we have named the factory, not the note.

And then there are the words that are not wrong so much as empty. System is every object, because every object is a subsystem of something. Audio is everything: the signal, the hardware, the file, the domain, the output. A word that means everything means nothing.

That cost us hours. So we stopped using such words.

## The wrong notes are on purpose

In jazz, a note that sounds wrong is rarely an accident. The player knows the rules well enough to know exactly which one is being bent, and why. The wrong notes rest on stricter rules than the right ones.

Our names work the same way. Some of them look wrong. None of them are.

## Plain words

Where a plain word is clear, we use it. A `Note` has a `pitch` and a `velocity`. Notes go in a `Part`, and parts go in a `Bar`. A `Program` is a program. Nobody has to learn these, and that's the point.

## Our own words

Where every plain word is taken, we make a new one. A `Blip` is an instrument: a wave, with a volume, an envelope, a filter and an LFO. A blip with a generated wave is a `Bleep`, and a blip with a recording is a `Blop`. A `Phon` is one voice, playing. A `Mojo` is an effect on a note.

A new word arrives empty. It means exactly what we say it means, and nothing else, so we never have to ask which one.

## Bigger words

Sometimes a plain word is almost right and a bigger one is exactly right. Notes sounding together make a `Symphony`, and a symphony has `Movement`s. How fast a wave is read is its `spin`: double the spin, one octave up. How fast the bars go by is their `pace`.

## Mangled words

Suppose we want a police siren. Simple:

```text
ninonino = play(wave=Wave::SQUARE, lfo.form=Wave::SQUARE, lfo.spin=2, lfo.destination=LFO::PITCH);

```

We listen. Wait—that’s backward.

This is the exact fork where normal code starts to rot. We think: *okay, add an `inverted` field to the wave.* Or *add `INVERTED_SQUARE`.* Before long we have `inverted_sawtooth`, `inverted_custom`, a struct with three booleans nobody can combine, and an enum full of compound nouns.

So we mangle instead.

```text
noninoni = play(wave=Wave::SQUARE, lfo.form=Wave::SUAQER, lfo.spin=2, lfo.destination=LFO::PITCH);

```

Same slot. Same type. No extra field on the struct, no double-barreled enum value, just a sibling that says the exact same thing—backward.

The core of the system is the `Kernal`. A sine wave is `SINUS`, and its inverted sibling is `NISUS`. A sawtooth is `SAWTOOTH`, and flipped is `WASTOOTH`. A recording is `CUSTOM`, and played backward it’s `MUSTOC`.

There’s no table for this. A mangled name has to be mangled in a way we can actually recognize at 2 a.m., so to figure out the exact spelling, we have to use our brains.

## A straight face

The strictest rule is the last one: we never wink.

Read our tickets out loud and it sounds like we ate the wrong kind of mushrooms:

* “Create a noni-noni police siren with a `SUAQER` wave, and an intruder alarm with a `WASTOOTH`.”
* “An `Uroboros` reaching its own head will trigger the Screen of Finality.”
* “A `Phoner` is a thing that plays phons.”

We say all of it the way we’d say a printer prints.

In plain words, the second one says: *“when the audio buffer underflows, show the exception screen.”*

```text
uroboros.feed(data);

```

and we take from it:

```text
data = uroboros.consume();

```

`feed()` feeds the uroboros with datas. `consume()` consumes the uroboros' tail. The moment we drop the straight face, it becomes a gag. Keep it, and it becomes a vocabulary.


## Things that do, and things that are

A name ending in *-er* is something that acts. A `Bleeper` plays bleeps, a `Bloper` plays blops, a `Phoner` plays phons, and a `Tracker` tracks. A name without it is data: a `Blip`, a `Wave`, a `Note`. Data sits still, and the *-er*s do something with it.

Then there's `Filter`. It ends in *-er*, and it's data. For one day we spelled it `Filtr`, and `Header` became `Headr`. Then we changed them back, because nobody filts. A filter was never something that filts.

Knowing when a rule doesn't apply is the jazz part.

## Small standards

A few smaller rules hold the rest together.

Whatever names a kind, a type or a number is a `code`, and what goes with it is a `value`, like an opcode and its operand. A mojo has a code and a value.

Zero means nothing, so wherever a list can point to nothing, it starts at 1.

A name follows its point of view. `Note::C2` is a note, and `note.pitch` holds one. We never have to ask what the note's note is.

## Underneath

It looks like a joke, and it's meant to. But every name has exactly one meaning, every rule has a reason, and every exception is a decision. The discipline sits underneath the jokes; it just doesn't show.

Next time: advanced jamming.

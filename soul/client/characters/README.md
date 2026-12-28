# Characters

Everyone in Soul, in rooms and in games, is one of these. Sculpted by the scripts in `tools/characters`. The body under the clothes comes from MakeHuman's own base mesh and grown-up shapes (`mpfb2`, CC0, free for anything), read by `tools/characters/fit.py` into `person.bin` and `bends.bin`; no code of theirs is used. Heads, hands, feet, hair and clothes are ours. No outside textures or animations.

The one exception is `people.js`, which can show ready-made models. The list of them in `look.js` is empty, so everyone is made here and the creator has no People page. Add only models that may be given away under AGPLv3.

Everyone is a soft hand puppet (`BUILT` in `rig.js`): a foam head with a mouth that opens all the way across, a ball nose, big eyes, mittens. Lips stay close to a person's own skin: wide bright lips on a dark face are an old racist cartoon. Felt, stitches, ribs, zip teeth and strands are drawn by `stuff.js` on the graphics card and cost no triangles. They're left out far away and at low quality.

Games rely on these names, so keep them: `levels`, `level(1).geometry` with material group 1 as cloth, `joints`, `bones`, `scale`, `body`, `skeleton`, `state`, `reach`, `palm`, `bone`, `addMove`, `lookFor`, `load`.

## Using one

```js
import { Character, load, lookFor, addMove } from '../characters/character.js';

await load();                                        // optional: without it, they appear a moment after they're made
const c = new Character(lookFor(person.avatar, person.id));   // person.avatar is what the server sends
scene.add(c.group);
c.group.position.set(x, 0, z); c.group.rotation.y = a;        // feet at 0, facing +Z when a is 0
// every frame
c.update(dt, camera.position.distanceTo(c.group.position));   // the distance picks the level of detail
// when done
c.dispose();
```

Moves are written for ordinary proportions. Heads are a little bigger than that, so keep hands about 3 cm clear of them.

People move on every frame. `new Character(look, { smooth: false })` gives the older stop-motion look, twelve times a second. People also breathe, blink, look about and fidget by themselves; a game that drives the whole body makes them with `{ alive: false }`.

`c.height` is how tall they are in metres, hair and shoes included. `c.dress(look)` changes them. `c.target` is a plain cylinder to aim a Raycaster at; the body itself doesn't answer rays.

## Moving

```js
c.change('walk');                       // the one whole-body move from now on, faded in
c.state.phase += dt * 9.2;              // walk and run take their stride from this, so feet match the speed
c.play('wave', { only: 'upper', once: 2.5 });   // on top of it: upper, legs, head, armL or armR
c.stop('wave');
c.expression.talk = 0.6; c.expression.smile = 1;   // 0 to 1; blinking happens by itself
c.feel('hyped', 4);                     // a face for so many seconds; the names are in feelings.js
c.lookAt(point);                        // eyes and head follow a Vector3 in the world; null lets go
c.beat = beats;                         // beats counted since some moment, so dances land on them
c.reach('R', point, 1);                 // brings a hand to a Vector3 in the world, whatever is playing; much 0 lets go
c.hold('R', ball);                      // hangs an object in the palm; c.palm('R') is the place itself
c.bone('head')                          // any bone, a THREE.Bone
```

Moves so far: idle, walk, run, sit, desk, wave, dance, crossed, hips, cheer, ready (knees bent, hands up: a start for sports), and the emotes in `emotes.js`. The list `EMOTES` is what people send each other by number, so add new ones at its end only.

`light.js` holds the lamps, the soft shadows and the dark spot under feet; a room calls `lightPeople()` once.

A new move is a function that says how far each joint turns, `t` seconds after it began. Keep yours in your own files:

```js
addMove('dribble', (p, t, c) => {
  const b = Math.sin(t * 9);
  p.shift(0, -0.08, 0);                       // hips, in metres
  p.both('thigh', -0.5); p.both('shin', 0.8); // both sides, mirrored
  p.turn('armR', -0.6 + b * 0.15);            // radians: x, y, z
  p.turn('forearmR', -0.7 - b * 0.3);
});
```

- All zeros is standing straight with arms hanging and palms in, whatever the body's shape.
- x: an arm or thigh swings forward with minus, an elbow bends with minus, a knee bends with plus. z: an arm lifts sideways with plus on L and minus on R. y turns about the upright.
- L is the character's own left, which is +X.
- Add up what you want: moves are blended by how far they're faded in.

Bones: hips, spine, chest, neck, head, jaw; and with L or R: collar, arm, forearm, hand, index, indexTip, grip, gripTip (the other three fingers), thumb, thumbTip, thigh, shin, foot, toes, eye, lid, brow, lip.

## The look

One flat object, kept in the person's `avatar`. `look.js` has every choice, and `clean()` there is what the server runs on whatever a page sends.

- Colours, `#rrggbb`: skin, hair, eyes, top, legs, shoes, extra (hats, hijab, trims).
- Choices, a number into `CHOICES`: style (hair), wear, bottom, shoe, brow, beard, lash, paint (make-up), spots (freckles), glasses, ear, cans (headphones), chain.
- 0 to 100 with 50 in the middle: height, weight, muscle, frame, shoulders, chest_, hips, legs_, head, jaw, chin, cheeks, eyeSize, eyeTilt, eyeGap, nose, noseLong, noseUp, lips, mouth, ears.

Everything fits every body. A team kit is only a look: `{ ...look, wear: 5, bottom: 4, shoe: 1, top: team, legs: team }`. Body shape is for looks: don't let it change how well someone plays.

Looks saved before this existed still work.

## Baby hairs

`edges` in a look lays baby hairs along the hairline (`None`, `Soft`, `Swoops`, `Big swirls`) and goes with any hairstyle; a mask or a hijab covers them. `laid()` in `tools/characters/hair.mjs` draws them as paths on the skin. The combed-back styles use `SLEEK`, a hairline further back, so there is room for them. Looks saved before this have none.

## Long hair and hair colours

The extra long styles (`flowing()` and `longpony`, `longplait` in `hair.mjs`) reach the seat. Below the shoulders hair follows chest, spine and hips (`weigh`), lies over whatever chest or seat is under it (`swell`) and falls outside a jacket (`build.js`). In the creator, hair has the natural colours (`COLOURS.hair`; the first six are also what people get by themselves) in one row and a wheel for every other colour.

## Strands, and computers without a graphics card

The fine work is drawn twice: `WORK` in `stuff.js` for the graphics card and `fine.js` for `picture.js` without one. Change both. Hair has three kinds: `strands` (combed), `plait` (thin braids, woven) and `loc`; the scalp between braids and locs is combed (`scalp()`). In the creator `paint()` draws a quick plain picture while something changes, and `finely()` replaces it with every triangle, stitch and strand once it holds still, a few milliseconds at a time.

## Clothing lines

Ten lines, each made from one of tone's own apps, in `lines.js`. A garment has a line (`topBrand`, `coatBrand`, `legBrand`, `hatBrand`, `shoeBrand`: 0 is none, then 1 to 10) and a way of wearing it (`topPrint` and so on, into `PRINTS`). One app to a garment, never several. `pendant` hangs a line's icon on a chain. The cuts, names and marks are our own: don't add another company's logo, stripes or artwork.

- `marks.js` is the icons and names, drawn by `tools/characters/marks.mjs`. `prints.js` lays them on the cloth, on the graphics card and, plainer, without one (`inkAt`).
- `outfits.js` has whole outfits, four from each line, the third cut close to the body and the fourth for a night out. They only change clothes and jewelry.
- `forSport` takes prints, masks and jewelry off, so a team kit stays a team kit.
- A ski mask has one opening for both eyes and none for the mouth, for the same reason lips stay close to the skin.
- The new pieces are sculpted in `tools/characters/streetwear.mjs`.

## Weight

Four draws per character. Near is about 45,000 triangles, middle 15,000, far 4,000; `Character.detail` (`high`, `medium`, `low`) sets the distances and how many people at once get the near one (12, 6, 3); in a crowd that's whoever is closest. The middle one has the same stitches and strands, only fewer triangles. New levels are made one at a time. `Character.strain` (0 to 2) is turned up by the room when the computer can't keep up, and full detail is then only for the closest. Without a graphics card, `picture.js` draws the same character with the processor.

## Making parts again

`node tools/characters/bake.mjs hair.long top` sculpts those parts again and writes `shapes.js`. With no names it uses what's cached and only makes what's missing. `node tools/characters/look.html.mjs out.png shots.json` photographs them.

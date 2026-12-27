// Words for Who's the Ghostwriter and bars for Finish the Bar. All of it was written for Soul.
const pair = text => { const [a, b, both, onlyA, onlyB] = text.split('|'), list = s => s.split(',').map(c => c.trim()); return { a: [a, list(onlyA)], b: [b, list(onlyB)], both: list(both) }; };
/** Two words that are nearly the same thing, with clues that fit both and clues that fit only one. */
export const WORDS = [
  'Vinyl|Cassette|you flip it over, two sides, old school|needle, big sleeve, it spins, crackle|pencil, rewind, it gets tangled, fits a pocket',
  'Microphone|Megaphone|speak up, hold it close, loud|studio, on a stand, cover it with foam, plug it in|protest, coach, cone, battery',
  'Guitar|Violin|strings, it’s made of wood, tune it|frets, pick, campfire, amp|bow, chin, orchestra, tiny',
  'Piano|Organ|keys, ten fingers, sit down for it|hammers, pedals for your feet, recital, grand|church, pipes, long notes, baseball game',
  'Headphones|Speakers|turn it up, music comes out, left and right|on your head, private, long cable, airplane|neighbours, shake the wall, party, big box',
  'Chorus|Verse|part of a song, you write it, some lines|everybody sings it, it comes back, catchy, hook|tells the story, sixteen bars, comes first, feature',
  'Producer|Engineer|in the studio, late nights, credits|makes the beat, has a tag, melodies, signs artists|faders, cleans it up, plugs things in, levels',
  'Concert|Festival|tickets, crowd, live|one night, encore, front row, arena|tents, whole weekend, mud, many stages',
  'Drummer|Dancer|keeps time, sweats, on stage|sticks, sits at the back, loud, cymbals|feet, choreography, mirrors, stretches',
  'Pizza|Burger|cheese, takeaway, late night|slices, square box, oven, crust|bun, grill, fries with it, patty',
  'Coffee|Tea|hot cup, morning, some take sugar|beans, dark, barista, espresso|leaves, bag, kettle, afternoon',
  'Beach|Pool|swim, sunscreen, summer|sand, waves, shells, surf|chlorine, diving board, tiles, backyard',
  'Taxi|Bus|it takes you there, you pay, city|back seat, meter, wave at it, yellow|stops, standing room, a route, big windows',
  'Snow|Rain|weather, stay inside, it falls|white, shovel, cold hands, sled|puddles, umbrella, wet shoes, drops on the window',
  'Barber|Tailor|sit still, he makes you look good, appointment|clippers, fade, chair, line up|suit, measuring tape, needle, hem',
  'Basketball|Football|a ball, a team, a coach|hoop, dribble, sneakers, dunk|helmet, touchdown, grass, tackle',
  'Sneakers|Boots|on your feet, laces, a pair|running, limited drop, white soles, gym|winter, heavy, leather, hiking',
  'Birthday|Wedding|cake, guests, photos|candles, every year, older, a song for you|rings, vows, white dress, first dance',
  'Laptop|Phone|a screen, it needs charging, everyone has one|keyboard, folds shut, desk, trackpad|pocket, calls, selfies, cracked glass',
  'Castle|Hotel|many rooms, big doors, somebody opens for you|king, moat, stone, knights|lobby, minibar, check out, room service',
  'Lion|Tiger|big cat, roars, zoo|mane, pride, king, savanna|stripes, orange, jungle, swims',
  'Moon|Sun|up there, round, you see it every day|night, craters, astronauts, tides|hot, bright, shades, warm',
  'Dentist|Doctor|white coat, waiting room, nobody likes going|teeth, drill, open wide, floss|stethoscope, prescription, flu, checkup',
  'Movie|Play|actors, a story, sit in the dark|popcorn, camera, sequel, trailer|theatre, curtain, live, intermission',
  'Diamond|Gold|expensive, jewelry, shiny|hard, clear, ring, carats|chain, yellow, melt it, first place',
  'Camera|Mirror|you see yourself, glass, pose|lens, flash, film, tripod|bathroom, reflection, breaking it is bad luck, wall',
].map(pair);

const bar = (first, ...next) => ({ bar: first, next });
/** A first line, and ways for a computer player to follow it. */
export const BARS = [
  bar('Came in the booth with nothing but a dream', 'left with a hook and a brand new team', 'now the lights so bright I can hear them gleam', 'mama on the wall smiling in the frame like a queen', 'headphones on and the world on mute, so serene', 'ten bars later I was running on steam', 'wrote it on a napkin next to coffee and cream', 'the walls got foam but they still heard me scream'),
  bar('They told me slow down, I was only in third', 'I shifted my tone and I doubled every word', 'the engine kept humming the song that I heard', 'now the whole block quiet like a late-night bird', 'I waved in the mirror till the skyline blurred', 'if patience is a class then I must have deferred', 'took the long way home just to finish the verse', 'they were still at the light when the chorus occurred'),
  bar('Rain on the window, the snare keeps knocking', 'I open up the file and the clock starts stopping', 'the kettle on the stove got a rhythm, it’s popping', 'every drop on the glass is a hi-hat dropping', 'neighbour bang the wall but his timing is shocking', 'got a pen full of storms and a verse worth rocking', 'one light in the city and it’s me still talking', 'shoes by the door but the beat went walking'),
  bar('Grandma had a saying that I keep in my pocket', '“if the door won’t open, build a tune that unlocks it”', '“love is the plug, you just look for the socket”', '“keep your feet on the ground and your eyes on the rocket”', 'I put it in the song so nobody could block it', 'gold in the words but she never would hock it', 'I wind it up slow like an old silver locket', 'she said it so soft but the whole room clocked it'),
  bar('Two in the morning and the city’s on low', 'but the bass in my chest never learned to go slow', 'the street lights nod like they already know', 'got one more take and an hour to go', 'the moon hit the desk like a one-man show', 'my shadow on the wall got a better flow', 'the pizza is cold but the melody’s dough', 'I whisper to the mic and it whispers hello'),
  bar('I got a brand new plan and the same old crew', 'one on the keys and the rest on the clue', 'we split every dream and the pizza in two', 'same busted van but the engine is new', 'we were broke in the red, now we vibe in the blue', 'nobody gets left when the night gets through', 'the map got wrinkled but the road is true', 'if I shine, look closer, that’s them shining too'),
  bar('My shoes got stories that my mouth won’t tell', 'like the night that we danced till the ceiling fell', 'every scuff is a chapter and the laces spell', 'they squeak on the truth like a front door bell', 'left one is heaven and the right one’s hell', 'they walked out of trouble and they walked out well', 'been up every hill like a snail with a shell', 'and the soles gave out but they never would sell'),
  bar('Turn the vocals up, let the back row hear', 'I sang it to the front and it landed in the rear', 'there’s a kid by the exit with a grin ear to ear', 'took a small little room and I made it a sphere', 'every hand in the air like an atmosphere', 'I waited on this moment for a leap of a year', 'if the speakers give out I got lungs right here', 'even the bartender put down a beer'),
  bar('Money on the table but my mind’s on the melody', 'counted up the notes and they all sound heavenly', 'I’d trade you the stack for a new kind of energy', 'the bank wants a number, I hand them a symphony', 'the rich man hums it and he hums it in jealousy', 'you can cash out the crown, you can’t cash out the memory', 'the change in my pocket keeps time like a century', 'broke or not broke, the tune stays friends with me'),
  bar('Caught a flat tire on the road to the top', 'so I tapped on the rim till I heard the beat drop', 'made a song out of waiting and I sold out the shop', 'took the stairs for the chorus and I never did stop', 'a tow truck driver gave my demo a bop', 'now I roll on three wheels and a bunny hop', 'the view from the shoulder was a beautiful prop', 'turned a nail in the rubber to a needle on wax, pop'),
  bar('Summer in the city, all the windows down', 'every car is a radio dragging through town', 'hydrant on the corner washing dust off the crown', 'I found me a rhythm that the heat can’t drown', 'ice cream truck got the funkiest sound', 'even the pigeons had to come gather round', 'the sun hit the bricks and it painted them brown', 'left all of my worries in the lost and found'),
  bar('I don’t chase clout, I just water the seed', 'one leaf at a time till it’s all that you need', 'the garden don’t brag but it still going to feed', 'the weeds talk loud at incredible speed', 'come back in the spring, it’ll be hard to misread', 'got dirt on my hands and it’s good dirt indeed', 'let the roots do the talking while the flowers proofread', 'patience is a verse that I learned how to read'),
  bar('Last night I wrote a letter to my younger self', 'said “the trophies get dusty, take the joy off the shelf”', 'told him “hold on to laughter, it’s a kind of wealth”', 'he wrote back “cool story, did you look after your health?”', 'signed it with a melody and mailed it by stealth', 'put a stamp on the hook and the hook sent itself', '“the beat that you’re scared of is the best that you’ve felt”', 'folded it up small like the cards I was dealt'),
  bar('The beat so cold it could freeze this drink', 'had to put on a coat just to sit here and think', 'penguins in the booth and they nod, then they blink', 'my pen got frostbite and it snowed out the ink', 'the snare hit the floor like a skate on a rink', 'the plumber came running, there was ice in the sink', 'the hook is a mammoth and it’s nowhere near extinct', 'even my breath came out shaped like a wink'),
  bar('Everybody quiet when the bassline talks', 'it pulls up a chair and it takes off its socks', 'it whispers one word and the whole house rocks', 'the picture frames shake and they open the locks', 'it tells you a secret that it hid in the box', 'the ceiling fan bows and the staircase walks', 'even the dog keeps an eye on the clocks', 'it hums to the stars and the moon knocks knocks'),
  bar('One more round and then I’m going home', 'said that at nine to a crowd in the dome', 'said it so often that they carved it in chrome', 'but the hook had me sitting like a garden gnome', 'my key’s in the door but my mind likes to roam', 'I wrote half an album on the back of my phone', 'the bus went without me and I walked with a poem', 'the night waved goodbye in a milkshake foam'),
];

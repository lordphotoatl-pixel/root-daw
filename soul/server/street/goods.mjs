// What Tico Rico and the vending machine have, and what it costs in play chips. The server decides with this, and the window writes its cards with it.
// Everything here is a pretend thing in a cartoon. Play chips can't be bought, sold or turned into anything, so nothing here ever costs money.
/** `count` is how many are in one, `most` how many of it somebody can carry, and `grown` means it is only for people who told the server they are 18 or older. */
export const GOODS = {
  root: { price: 5, count: 1, most: 5, at: 'machine' }, kiln: { price: 5, count: 1, most: 5, at: 'machine' }, echo: { price: 5, count: 1, most: 5, at: 'machine' }, stomp: { price: 5, count: 1, most: 5, at: 'machine' }, soul: { price: 5, count: 1, most: 5, at: 'machine' },
  cup: { price: 5, count: 1, most: 5, at: 'machine', grown: true }, papers: { price: 10, count: 10, most: 10, at: 'machine', grown: true }, wraps: { price: 10, count: 5, most: 5, at: 'machine', grown: true },
  weed: { price: 100, count: 10, most: 10, at: 'tico', grown: true }, blow: { price: 150, count: 10, most: 10, at: 'tico', grown: true }, percs: { price: 120, count: 10, most: 10, at: 'tico', grown: true }, lean: { price: 120, count: 10, most: 10, at: 'tico', grown: true } };
export const SODA_IDS = ['root', 'kiln', 'echo', 'stomp', 'soul'], ROLLING = ['papers', 'wraps'];
/** How long each move takes from start to end, in seconds, and what stays in the hand afterwards and for how long. */
export const MOVES = { weed: { secs: 11.2, keeps: 'smoke', lasts: 90 }, blow: { secs: 5.7 }, percs: { secs: 5.2 }, lean: { secs: 9.6, keeps: 'cup', lasts: 120 } };
/** Where the two of them stand: the room, the spot, and how close somebody has to be. */
export const SPOTS = { tico: { kind: 'alley', x: -5.9, z: 4.2, reach: 3.4 }, machine: { kind: 'arcade', x: 2.75, z: -6.05, reach: 3 }, dayo: { kind: 'alley', x: -2.55, z: 4.2, reach: 3.4 } };
/** What Dapper Dayo asks for a CD of one of your own mixes, how many he lays out, and which of Tico's remarks go with a sale. */
export const CD = { price: 5, most: 40 }, SAID = { sold: ['sold1', 'sold2', 'sold3', 'sold4', 'sold5', 'sold6', 'sold7', 'sold8', 'sold9'], broke: ['broke', 'broke2', 'broke3'] };
/** The question has a number. If what it asks about ever changes, the number goes up and everybody is asked again. */
export const QUESTION = 1, WAIT = 7 * 86400000;

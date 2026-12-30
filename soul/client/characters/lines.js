// The ten clothing lines, each made from one of tone's apps, and the ways its icon is worn. No drawings in here: the server reads this too.
/** The order is part of the format: add at the end only. main: the line's own colour. second: what goes with it. ink: the icon's layers. edge: a line round icons that would get lost on dark cloth. */
export const LINES = [
  { name: 'Root', main: '#17a06a', second: '#0c4a33', ink: ['#f3f1ea', '#17a06a', '#0c4a33'] },
  { name: 'Kiln', main: '#d9601a', second: '#5a2109', ink: ['#f0691c', '#ffd35a', '#5a2109'] },
  { name: 'Echo', main: '#19a5a1', second: '#0b4650', ink: ['#e9fbf8', '#ff7a59', '#0b4650'] },
  { name: 'Stomp', main: '#f3f3f0', second: '#5c5f68', ink: ['#f3f3f0', '#17181c', '#5c5f68'] },
  { name: 'Soul', main: '#e8485b', second: '#4a2630', ink: ['#f2566a', '#ffffff', '#4a2630'] },
  { name: 'Wordsmith', main: '#4f46b8', second: '#d9685f', ink: ['#f5f3ff', '#232a5c', '#ff5a52'], edge: '#4f46b8' },
  { name: 'Hooligan', main: '#46b324', second: '#12430a', ink: ['#101014', '#ffffff', '#f2b22c'], edge: '#ffffff' },
  { name: 'Shenaniganz', main: '#efeee9', second: '#101014', ink: ['#101014', '#ffffff', '#f2b22c'], edge: '#ffffff' },
  { name: 'Loot', main: '#dd2a40', second: '#e9b33a', ink: ['#dd2a40', '#ffc83d', '#ffffff'], edge: '#ffffff' },
  { name: 'Crowbar', main: '#b81f3c', second: '#2b0a14', ink: ['#ff4a63', '#ffd3d9', '#2b0a14'] },
];
export const NAMES = LINES.map(l => l.name);
/** Ways to wear an icon. The order is part of the format: add at the end only. */
export const PRINTS = ['Small logo', 'Big logo', 'Name and logo', 'Small front, big back', 'All over', 'Logo camo', 'Down the sides', 'Patches', 'Tie-dye', 'Stripe'];

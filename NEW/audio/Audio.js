import { Audible } from './Audible.js';
import { CROWD_CHEERING } from '../build/audio/CROWD_CHEERING.js';
import { CROWD_BOOING } from '../build/audio/CROWD_BOOING.js';

export const audio = [new Audible(CROWD_CHEERING), new Audible(CROWD_BOOING)];

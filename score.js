// True Nature. The caption boundaries below also cue the water and gulls.
// Times are seconds on the recording. An empty caption clears the previous line.
const lines = [[13.12,"I watched the shoreline breathe"],[16.85,"Like it knew my name"],[19.9,"Salt on the wooden rail"],[24,"Rain in the cane"],[27.06,"The gulls cut silver arcs"],[31.08,"Over sleeping stone"],[34.28,"And every root below"],[37.54,"Was learning how to grow"],[40.83,""],[42.88,"Then the water rose"],[45.61,"The reflections meet its eyes"],[49.1,"Pulled the core from my bones"],[50.96,"Laid the light at my feet for me to walk"],[56.33,"True Nature unfolding"],[59.86,"True Nature unfolding"],[63.56,"The seas growing tall"],[66.21,"In wisdom like trees"],[70.04,"oh, true nature"],[72.7,""],[77.1,"oh, true nature"],[79.9,""],[84.6,"True Nature unfolding"],[88.17,"True Nature unfolding"],[91.91,"I bend to the tide"],[94.35,"And it bends me free"],[97.6,""],[105.84,"A river wore the moon"],[109.27,"Like a ring of glass"],[112.64,"I saw the old pine stand"],[115.96,"Watching shadows pass"],[119.32,"The hill kept its silence"],[123.4,"But the moss still sang"],[127.03,"Every wound I hid"],[130.03,"Found a gentler hand"],[134.71,"Then the water rose"],[136.75,"And the sky came near"],[138.56,"Every broken part of me"],[140.63,"Started crystal-clear"],[144.7,""],[148.2,"True Nature unfolding"],[151.75,"True Nature unfolding"],[155.58,"The seas growing tall"],[158.1,"In wisdom like trees"],[161.95,"oh, true nature"],[164.7,""],[169.35,"oh, true nature"],[171.8,""],[176.38,"True Nature unfolding"],[179.85,"True Nature unfolding"],[183.62,"I bend to the tide"],[186.05,"And it bends me free"],[189.45,""],[191.92,"I used to call it loss"],[195.62,"When the flood came in"],[198.76,"Now I see the wide, wild way"],[201.72,"A beginning lives within"],[205.62,"One hand to the driftwood"],[209.18,"One hand to the flame"],[212.43,"The whole world humming low"],[216.56,"Saying I'm the same"],[218.88,"True Nature unfolding"],[222.39,"True Nature unfolding"],[226.24,"The seas growing tall"],[228.98,"In wisdom like trees"],[232.86,"oh, true nature"],[235.4,""],[240.04,"oh, true nature"],[242.6,""],[247.28,"True Nature unfolding"],[250.85,"True Nature unfolding"],[254.78,"I bend to the tide"],[257.21,"And it bends me free"],[261.55,"True Nature unfolding"],[265.09,"True Nature unfolding"],[268.99,"The seas growing tall"],[271.77,"In wisdom like trees"]];

// Each row names a caption index and the strength of four accents at its onset.
// Zero means the artist's ordinary current or glide continues unchanged.
const shoreKeys = [
  // line  swell  flow  glint  flight
  [ 0,    .46,   .09,  .06,   .08], // shoreline breath
  [ 1,    .07,   .03,  .02,   .12],
  [ 2,    .14,   .12,  .21,   .08],
  [ 3,    .20,   .66,  .06,   .10], // rain
  [ 4,    .12,   .26,  .31,  1.00], // gulls cut silver arcs
  [ 5,    .02,   .02,  .04,   .18],
  [ 7,    .14,   .22,  .06,   .04],
  [ 9,    .70,   .48,  .16,   .00], // water rises
  [10,    .38,   .16,  .60,   .06], // reflections
  [11,    .12,   .11,  .09,   .04],
  [12,    .17,   .15,  .67,   .06], // light on the water
  [13,    .19,   .13,  .15,   .20],
  [14,    .32,   .19,  .20,   .14],
  [15,    .65,   .33,  .28,   .08], // seas growing tall
  [16,    .16,   .14,  .10,   .11],
  [18,    .00,   .00,  .00,   .00],
  [19,    .10,   .05,  .15,   .12],
  [20,    .01,   .00,  .02,   .07],
  [22,    .26,   .10,  .12,   .06],
  [23,    .56,   .22,  .16,   .11], // bend to the tide
  [24,    .21,   .08,  .27,   .47], // free
  [25,    .00,   .00,  .04,   .08],
  [26,    .28,   .78,  .36,   .00], // river
  [27,    .09,   .22,  .62,   .06], // glass
  [28,    .04,   .10,  .12,   .08],
  [29,    .02,   .08,  .03,   .20],
  [30,    .00,   .00,  .00,   .00], // silence
  [31,    .03,   .23,  .10,   .04],
  [33,    .06,   .03,  .05,   .02],
  [34,    .73,   .54,  .10,   .04], // water rises
  [35,    .51,   .27,  .27,   .43], // sky
  [36,    .23,   .13,  .12,   .26],
  [37,    .15,   .11,  .71,   .08], // crystal-clear
  [38,    .00,   .00,  .00,   .00],
  [40,    .36,   .22,  .12,   .18],
  [41,    .69,   .36,  .24,   .11],
  [42,    .17,   .13,  .10,   .05],
  [44,    .00,   .00,  .00,   .00],
  [45,    .13,   .09,  .12,   .15],
  [46,    .02,   .02,  .03,   .06],
  [48,    .30,   .16,  .15,   .04],
  [49,    .60,   .23,  .19,   .12],
  [50,    .19,   .09,  .28,   .53],
  [52,    .00,   .00,  .00,   .00],
  [53,    .82,   .89,  .15,   .14], // flood
  [54,    .52,   .34,  .26,   .58], // wide, wild way
  [55,    .15,   .12,  .11,   .22],
  [56,    .35,   .16,  .06,   .09],
  [57,    .17,   .12,  .46,   .06], // flame
  [58,    .07,   .06,  .05,   .04],
  [59,    .02,   .01,  .02,   .04],
  [61,    .37,   .24,  .15,   .15],
  [62,    .73,   .38,  .28,   .12],
  [63,    .18,   .14,  .09,   .04],
  [65,    .00,   .00,  .00,   .00],
  [66,    .12,   .10,  .14,   .15],
  [67,    .01,   .00,  .00,   .06],
  [69,    .29,   .15,  .16,   .05],
  [70,    .62,   .25,  .16,   .11],
  [71,    .19,   .10,  .31,   .55],
  [72,    .17,   .12,  .12,   .17],
  [73,    .30,   .20,  .10,   .10],
  [74,    .58,   .29,  .21,   .04],
  [75,    .10,   .06,  .08,   .03]
].map(([i, ...levels]) => [lines[i][0], ...levels]);
shoreKeys.unshift([lines[0][0] - 4, 0, 0, 0, 0]);
shoreKeys.push([276.6, 0, 0, 0, 0]);

// The song clock is the only input. A seek, stall or skipped paint therefore
// lands on the same accent as uninterrupted playback. Hermite interpolation
// eases into and out of each lyric with zero velocity and no overshoot.
function shoreCue(t) {
  let lo = 0, hi = shoreKeys.length - 1;
  if (!(t > shoreKeys[lo][0] && t < shoreKeys[hi][0])) {
    return {swell: 0, flow: 0, glint: 0, flight: 0};
  }
  while (hi - lo > 1) {
    const mid = (lo + hi) >> 1;
    if (shoreKeys[mid][0] <= t) lo = mid;
    else hi = mid;
  }
  const a = shoreKeys[lo], b = shoreKeys[hi];
  const u = (t - a[0]) / (b[0] - a[0]);
  const k = u * u * (3 - 2 * u);
  return {
    swell:  a[1] + (b[1] - a[1]) * k,
    flow:   a[2] + (b[2] - a[2]) * k,
    glint:  a[3] + (b[3] - a[3]) * k,
    flight: a[4] + (b[4] - a[4]) * k
  };
}

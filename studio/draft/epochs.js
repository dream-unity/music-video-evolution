// Phases of the same central seal as the master. Never cover the hands
// or introduce an extra light at time zero. Each arc grows from its own
// point of origin, leaving gaps in the engraving at the horizon.
function epochs(c,t,fade) {
  if (t<4.2 || t>261.55) return;
  const {sin,cos,PI}=Math;
  const age=t<13.12?0:t<42.88?1:t<80?2:t<137.62?3:t<151.75?4:t<205.62?5:6;
  const pigment=['#fff4d2','#886843','#396678','#795038','#943d1c','#6e8290','#75552c'];
  const ink=fade(4.2,6,t)*(1-fade(254,261.55,t));
  c.translate(1437,374);
  // Cross the sky at different declinations in the lunar and stellar scenes.
  if (t<13.12 || (t>105.84 && t<112.64)) {
    const night=t<13.12 ? 1-fade(10.7,13.12,t) : fade(105.84,107,t)*(1-fade(110,112.64,t));
    c.fillStyle='#fff7d2';
    for (let i=1;i<=62;i++) {
      const p=i*2.399963+t*.13, r=34+239*Math.sqrt(i/62);
      c.globalAlpha=ink*night*(.52+.27*sin(2.9*t+i));
      c.beginPath();
      c.arc(r*cos(p),r*sin(p),.9+i%4*.46,0,2*PI);
      c.fill();
    }
    return;
  }
  // Alternating growth rings contract to the core at impact, then
  // expand through the ice and the arrival of human settlements.
  const impact=fade(137.62,143.1,t)*(1-fade(143.1,151.75,t));
  c.strokeStyle=pigment[age];
  c.lineCap='round';
  for (let i=0;i<7;i++) {
    const f=(t*.155+i/7)%1;
    const r=(154+116*f)*(1-.65*impact);
    c.globalAlpha=ink*.29*sin(PI*f)*(1-.4*impact);
    c.lineWidth=1+i%3*.47;
    for (const side of [0,PI]) {
      const a=.12+.18*(1+sin(t*.9+i));
      c.beginPath();
      for (let j=0;j<=44;j++) {
        const u=side+a+j*(PI-2*a)/44;
        const d=r+4*cos(u*5+2*f+t*.31)+3*sin(9*u-.8*t);
        c.lineTo(cos(u)*d,sin(u)*d);
      }
      c.stroke();
    }
  }
}

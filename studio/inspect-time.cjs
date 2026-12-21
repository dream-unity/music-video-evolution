#!/usr/bin/env node
'use strict';
// The enhanced inspection tools live only in the assembled review.
const fs = require('node:fs');
const path = require('node:path');
const filename = fs.realpathSync(process.argv[2]);
if (path.basename(filename) !== 'review.cjs' || fs.statSync(filename).nlink !== 1)
  throw Error('Use a disposable copy of review.cjs.');
for (let p = path.dirname(filename); p !== path.dirname(p); p = path.dirname(p))
  if (fs.existsSync(path.join(p, '.git', 'HEAD')) || fs.statSync(path.join(p,'.git'),{throwIfNoEntry:false})?.isFile()) throw Error('Do not edit a repository.');
let source = fs.readFileSync(filename,'utf8');
if (source.includes('id="inspection"')) throw Error('Inspection has already been added.');
function replace(oldText,newText) {
  if (source.split(oldText).length !== 2) throw Error('Unexpected review template around '+oldText);
  source=source.replace(oldText,()=>newText);
}
const views=[
  ['wide','Full scene','M3 5h18v14H3zM3 15l5-5 4 4 3-3 6 6'],
  ['peaks','Mountains','M2 18L9 5l4 7 3-5 6 11ZM6 11l3 1 2-2'],
  ['plants','Plants','M5 20l10-10M7 18C4 16 3 9 11 7c4-1 6-1 9-4 1 12-4 17-13 15ZM10 15l.5-4M13 13h3'],
  ['seal','Centre','M3 12h18M7 12a5 5 0 1 1 10 0 5 5 0 1 1-10 0M2 12a10 10 0 1 1 20 0 10 10 0 1 1-20 0'],
  ['coast','Coast','M2 13l3-7 6 1 6-3 5 10M7 13c1-4 7-4 8 1M2 17q3-2 5 0t5 0 5 0 5 0M4 20q3-1 5 0t5 0 5 0']
];
const icon=d=>'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="'+d+'"/></svg>';
const controls=`
  <div id="inspection" role="group" aria-label="Review tools">
    <div id="focusButtons" role="group" aria-label="View">
      ${views.map(([id,title,d],i)=>'<button data-view="'+id+'" aria-pressed="'+(i===0)+'" aria-controls="film">'+icon(d)+title+'</button>').join('')}
    </div>
    <label id="focusPicker">${icon('M3 9V4h5m8 0h5v5m0 6v5h-5m-8 0H3v-5M8 12h8m-4-4v8')}<select id="focusChoice" aria-label="View" aria-controls="film">${views.map(([id,title])=>'<option value="'+id+'">'+title+'</option>').join('')}</select></label>
    <input id="masterFile" type="file" accept=".mp4,video/mp4" aria-label="Select the True Nature 2904 × 1080 MP4" hidden>
    <button id="master" aria-label="Open the local 2904 × 1080 MP4" title="Open the local 2904 × 1080 MP4" aria-pressed="false" aria-controls="film"><b>HD</b><span>Open MP4</span></button>
    <button id="repeatScene" aria-label="Repeat chapter" aria-pressed="false" aria-controls="film" title="Repeat chapter">${icon('M16 2l4 4-4 4M20 6H8a5 5 0 0 0-5 5v1m5 10-4-4 4-4M4 18h12a5 5 0 0 0 5-5v-1')}<span>Repeat chapter</span></button>
    <label id="speedPicker">${icon('M3 18a10 10 0 1 1 18 0M12 14l5-6M6 12h1M9 8l.5 1M16 12h1M10.5 15a1.5 1.5 0 1 1 3 0 1.5 1.5 0 1 1-3 0')}<select id="speedChoice" aria-label="Playback speed" aria-controls="film">
      ${[.25,.5,.75,1,1.25,1.5,2].map(rate=>'<option value="'+rate+'" '+(rate===1?'selected':'')+'>'+rate+'×</option>').join('')}
    </select></label>
  </div>`;
const style=`
#frame{display:block;min-width:0}
#aperture{position:relative;overflow:hidden;isolation:isolate;width:100%;aspect-ratio:2904/1080;max-height:max(116px,calc(100svh - 296px))}
#film{position:absolute;inset:0;height:100%;width:100%;max-height:none;min-height:0;transform-origin:center;transition:transform .48s cubic-bezier(.22,.7,.25,1)}
#status{top:50%;left:50%;transform:translate(-50%,-50%)}
.detail #aperture{aspect-ratio:2/1}
.full #frame{width:100%;display:flex;flex:1 1 auto;aspect-ratio:auto;min-height:0}
.full #aperture{height:100%;max-height:none;aspect-ratio:auto}
#inspection,#focusButtons,#inspection label{display:flex;align-items:center}
#inspection{border-top:1px solid var(--thin);padding:5px 0 3px;gap:6px;flex:none}
#focusButtons{gap:2px}
#inspection button,#inspection label{gap:7px;color:#5b4934;font:500 13px/1.05 Arial,sans-serif;min-height:37px;padding:0 12px;white-space:nowrap}
#inspection button[aria-pressed=true]{background:var(--teal);color:#fffbec}
#inspection svg{width:17px;height:17px;flex:none}
#inspection label{padding:0 3px 0 10px;position:relative;border-radius:3px;gap:2px}
#inspection select{font:inherit;color:inherit;cursor:pointer;background:transparent;border:none;margin:0;min-height:37px;padding:0 20px 0 5px;appearance:none;-webkit-appearance:none}
#inspection select:focus-visible{outline:2px solid var(--teal);outline-offset:2px}
#inspection label:after{content:'';position:absolute;right:8px;top:calc(50% - 4px);width:5px;height:5px;transform:rotate(45deg);border:solid currentColor;border-width:0 1.5px 1.5px 0;pointer-events:none}
#inspection select option{color:var(--ink);background:#fff6e3}
#inspection label:hover,#inspection button[aria-pressed=false]:hover{background:#62471e0d;color:var(--teal)}
#inspection #master{margin-left:auto}
#master b{font:bold 10px/1.35 Arial,sans-serif;letter-spacing:.03em;padding:0 3px;border:1px solid currentColor;border-radius:3px}
#inspection button:disabled{cursor:progress}
#status{z-index:1;pointer-events:none;min-width:min(90%,360px);font-size:15px;line-height:1.4;border-radius:3px}
@media(min-width:871px) and (max-width:980px),(max-width:544px){#master span{display:none}}
@media(max-width:610px){#inspection #master{margin-left:0}}
@media(max-width:397px){#inspection #repeatScene span{display:none}#inspection #repeatScene{width:34px}}
@media(max-width:335px){#inspection #speedPicker svg{display:none}#inspection #master{padding-inline:5px}}
#inspection #focusPicker{display:none}
@media(min-width:950px) and (min-height:680px){
 main{width:min(94%,1530px,max(870px,calc(192svh - 497px)))}
}
@media(min-width:611px) and (max-height:805px) and (min-height:610px){
 header{height:65px}
 #caption{height:52px}
 .transport{padding-bottom:7px}
 .modes button{height:40px}
}
@media(max-width:610px) and (min-height:590px){
 #chapters,#lines{max-height:max(150px,calc(100svh - 35vw - 405px))}
 #deck.detail+section #chapters,#deck.detail+section #lines{max-height:max(150px,calc(100svh - 75vw - 405px))}
}
@media(max-width:1020px){#inspection button,#inspection label{padding-left:8px;padding-right:8px;font-size:12px;gap:4px}}
@media(max-width:870px){
 #inspection #focusButtons{display:none}
 #inspection #focusPicker{display:flex}
 #inspection label{border:1px solid var(--thin);padding:0 6px 0 9px;gap:1px}
 #inspection button,#inspection select{min-height:39px}
 #inspection button,#inspection label{font-size:13px}
 .detail #aperture{aspect-ratio:1.63}
}
@media(max-width:610px){
 #inspection{gap:2px;justify-content:space-between;padding:6px 0 4px}
 #inspection #repeatScene{margin-left:0}
 #inspection label{padding:0 4px 0 7px}
 #inspection select{padding:0 18px 0 4px}
 .detail #aperture{aspect-ratio:1.25}
 #scene{max-width:41vw;text-align:right;font-size:17px}
}
@media(max-width:412px){
 #inspection button,#inspection label{font-size:12px}
 #inspection #repeatScene span{width:46px;white-space:normal;text-align:left;line-height:1.12}
}
@media(max-width:348px){#inspection #repeatScene span{display:none}#inspection #repeatScene{width:38px}}
@media(max-height:510px) and (orientation:landscape){
 #aperture{max-height:max(100px,calc(100svh - 204px))}
 #inspection{padding:2px 0 0}
 #inspection button,#inspection label,#inspection select{min-height:31px;font-size:12px}
}
@media(prefers-reduced-motion:reduce){#film{transition:none}}
`;
function inspection(){
  // Plate units. Keep an entire subject visible regardless of the screen.
  const targets={
    wide:[720,268,1440,536],peaks:[224,174,448,348],
    plants:[227,316,454,360],seal:[720,197,350,314],coast:[1183,237,514,333]
  };
  const aperture=$('aperture'), choice=$('focusChoice');
  const viewButtons=Array.from($('focusButtons').children);
  let focus='wide', repeat=-1;
  function position(){
    const {width:w,height:h}=aperture.getBoundingClientRect();
    if(!w || !h) return;
    const [x,y,regionW,regionH]=targets[focus];
    const aspect=(film.videoWidth||2904)/(film.videoHeight||1080);
    const vw=Math.min(w,h*aspect), vh=vw/aspect;
    const zoom=focus==='wide'?1:Math.min(w/vw*1440/regionW,h/vh*536/regionH);
    const limit=(v,s)=>Math.min(Math.max(0,s),Math.max(-Math.max(0,s),v));
    const dx=limit((.5-x/1440)*vw*zoom,(vw*zoom-w)/2);
    const dy=limit((.5-y/536)*vh*zoom,(vh*zoom-h)/2);
    film.style.transform='translate('+dx+'px,'+dy+'px) scale('+zoom+')';
  }
  function setView(id){
    if(!Object.prototype.hasOwnProperty.call(targets,id))return;
    focus=choice.value=id;
    deck.classList.toggle('detail',focus!=='wide');
    for(const button of viewButtons)button.setAttribute('aria-pressed',String(button.dataset.view===id));
    position();
  }
  for(const button of viewButtons)button.onclick=()=>setView(button.dataset.view);
  choice.onchange=()=>setView(choice.value);
  $('speedChoice').onchange=e=>{film.playbackRate=Number(e.target.value);};
  // Probe local file metadata before changing the active player. Reuse
  // the original embedded Blob to return instantly to the compact movie.
  const master=$('master'), pick=$('masterFile');
  let embedded='', local='', activeHD=false, switching=false, notice=0;
  let last={time:0,play:false};
  function message(text){
    clearTimeout(notice);
    $('status').textContent=text;
    notice=setTimeout(()=>{if($('status').textContent===text)$('status').textContent='';},4400);
  }
  function changeSource(hd,fallback=false){
    if(!embedded)embedded=film.src;
    if(!fallback)last={time:film.currentTime,play:!film.paused&&!film.ended};
    const {time,play}=last;
    const rate=Number($('speedChoice').value);
    clearTimeout(notice);
    switching=true;
    master.disabled=true;
    film.pause();
    activeHD=hd;
    master.setAttribute('aria-pressed',String(hd));
    master.title=hd?'Return to embedded preview':local?'Play the local HD film':'Open the local 2904 × 1080 MP4';
    master.setAttribute('aria-label',master.title);
    master.querySelector('span').textContent=hd?'Use preview':local?'Use HD':'Open MP4';
    $('status').textContent=hd?'Opening HD…':'Opening preview…';
    film.defaultPlaybackRate=rate;
    film.src=hd?local:embedded;
    film.currentTime=time;
    film.addEventListener('loadedmetadata',()=>{
      film.playbackRate=rate;
      if(Math.abs(film.currentTime-time)>.15)seek(time);
    },{once:true});
    film.addEventListener('loadeddata',()=>{
      master.disabled=switching=false;
      if(fallback)message('Could not play that HD file. The preview is back.');
      else $('status').textContent='';
      if(play && film.paused)film.play().catch(buttonState);
    },{once:true});
  }
  master.onclick=()=>{
    if(activeHD||local)changeSource(!activeHD);
    else pick.click();
  };
  pick.onchange=()=>{
    const file=pick.files[0];
    pick.value='';
    if(!file)return;
    master.disabled=true;
    const url=URL.createObjectURL(file);
    const sample=document.createElement('video');
    sample.preload='metadata';sample.muted=true;
    function finish(failure){
      clearTimeout(timer);
      sample.onloadedmetadata=sample.onerror=null;
      sample.removeAttribute('src');sample.load();
      if(failure){
        URL.revokeObjectURL(url);master.disabled=false;message(failure);return;
      }
      local=url;
      changeSource(true);
    }
    const timer=setTimeout(()=>finish('Could not read the file. Select the full True Nature MP4.'),10000);
    sample.onloadedmetadata=()=>{
      if(sample.videoWidth!==2904 || sample.videoHeight!==1080)
        return finish('Select the 2904 × 1080 True Nature MP4.');
      if(!Number.isFinite(sample.duration) || Math.abs(sample.duration-duration)>.06)
        return finish('The duration does not match. Select the full 4:37 True Nature MP4.');
      finish();
    };
    sample.onerror=()=>finish('Could not open this file. Select the full True Nature MP4.');
    sample.src=url;
  };
  film.addEventListener('timeupdate',()=>{
    if(activeHD&&!switching&&!film.error)last={time:film.currentTime,play:!film.paused&&!film.ended};
  });
  film.addEventListener('error',()=>{
    if(!activeHD)return;
    URL.revokeObjectURL(local);local='';
    changeSource(false,true);
  });
  $('repeatScene').onclick=()=>{
    repeat=repeat<0?Math.max(0,indexAt(chapters,film.currentTime)):-1;
    $('repeatScene').setAttribute('aria-pressed',String(repeat>=0));
    if(repeat>=0 && film.ended)seek(chapters[repeat][0]);
  };
  function followSeek(){
    if(repeat>=0 && !dragging)repeat=Math.max(0,indexAt(chapters,film.currentTime));
  }
  function cycle(){
    if(switching || repeat<0 || dragging || film.seeking || film.paused || film.ended)return;
    if(film.currentTime>=(chapters[repeat+1]?.[0]??duration)-.003)seek(chapters[repeat][0]);
  }
  film.addEventListener('seeking',followSeek);
  film.addEventListener('seeked',followSeek);
  film.addEventListener('ended',()=>{
    if(repeat<0 || dragging)return;
    seek(chapters[repeat][0]);
    film.play().catch(buttonState);
  });
  film.addEventListener('loadedmetadata',position);
  if('ResizeObserver' in window)new ResizeObserver(position).observe(aperture);
  else window.addEventListener('resize',position);
  position();
  const studies=[
    [0, 'peaks', 'First light across the western divide'],
    [3.9, 'plants', 'A meadow flowers and sheds seed'],
    [11.47, 'seal', 'Tidal lines curl into a fingerprint'],
    [12.6, 'wide', 'The shore breathes with a whale'],
    [18.55, 'seal', 'Salt grows, then dissolves in the rain'],
    [22.3, 'plants', 'Cane rises behind the wet rail'],
    [26.9, 'coast', 'An arch loses its roof'],
    [32.57, 'seal', 'A seed sends roots into the dark'],
    [34.42, 'peaks', 'A volcano breaks through the ridge'],
    [43.2, 'seal', 'Reflections meet and the spine releases its light'],
    [53.66, 'plants', 'Tree ferns unfurl above the shore'],
    [55.45, 'coast', 'Trilobites cross the seabed'],
    [59.86, 'seal', 'A spiral shell builds its chambers'],
    [74.2, 'seal', 'A fin becomes a weight-bearing limb'],
    [79.44, 'peaks', 'Giant insects skim the young forest'],
    [84.6, 'plants', 'A ginkgo grows a crown and turns gold'],
    [104.7, 'wide', 'Moonlight circles the river as dinosaurs browse'],
    [108.5, 'peaks', 'The old pine rises above the falls'],
    [119.3, 'seal', 'A fossil leaf splits and heals'],
    [124.5, 'coast', 'A horned dinosaur crosses the new land'],
    [137.62, 'wide', 'Impact and the ash cloud'],
    [147.6, 'wide', 'The first green shoots after impact'],
    [149.2, 'plants', 'From caterpillar to butterfly'],
    [162.38, 'coast', 'A fox listens and springs'],
    [168.8, 'wide', 'Glacial advance and mammoths'],
    [186.9, 'plants', 'The second pine falls before the flood'],
    [190.5, 'coast', 'The bridge gives way as the sea rises'],
    [204.88, 'wide', 'Salmon leap beside the driftwood and flame'],
    [212.25, 'seal', 'Four profiles in the firelight'],
    [217.11, 'plants', 'A maple turns as a new pine takes hold'],
    [229.9, 'coast', 'The harbour grows from a village'],
    [246.94, 'seal', 'Two fins become hands'],
    [265.09, 'seal', 'The index fingers meet and a tree branches']
  ];
  const reel=$('studies'), switcher=$('showStudy');
  switcher.firstElementChild.textContent=studies.length;
  for(const [at,region,caption] of studies){
    const b=document.createElement('button');
    const time=document.createElement('span'), label=document.createElement('span');
    time.textContent=clock(at);
    time.className='stamp';label.textContent=caption;
    b.append(time,label);
    b.onclick=()=>{
      if(switching)return;
      setView(region);seek(at);
      if(film.paused)playback();
      if(deck.getBoundingClientRect().top<0)deck.scrollIntoView({block:'nearest'});
    };
    reel.append(b);
  }
  switcher.onclick=()=>{
    for(const key of ['showLines','showScenes']){
      $(key).classList.remove('selected');
      $(key).setAttribute('aria-pressed','false');
    }
    switcher.classList.add('selected');
    switcher.setAttribute('aria-pressed','true');
    $('browse').hidden=gallery.hidden=transcript.hidden=true;
    reel.hidden=false;
  };
  cycle.followSeek=followSeek;
  return cycle;
}
replace('</style>',style+'</style>');
replace('<video id="film"','<div id="aperture"><video id="film"');
replace('</video><div id="status"','</video></div><div id="status"');
replace('</section>\n<section aria-label="Jump to a moment">',controls+'\n</section>\n<section aria-label="Jump to a moment">');
replace('if(e.ctrlKey || e.altKey || e.metaKey) return;', "if(e.ctrlKey || e.altKey || e.metaKey || (e.target.tagName==='SELECT' && e.key!=='Escape')) return;");
replace('  draw(0); limits();','  const repeatCheck=('+inspection.toString()+')();\n  draw(0); limits();');
replace('    raf=requestAnimationFrame(tick);','    repeatCheck();\n    raf=requestAnimationFrame(tick);');
replace('    track(); revealChapter(); revealLine();', '    repeatCheck.followSeek(); track(); revealChapter(); revealLine();');
replace('  function mode(lines) {',`  function mode(lines) {
    $('studies').hidden=true;
    $('showStudy').classList.remove('selected');
    $('showStudy').setAttribute('aria-pressed','false');`);
replace('Lyrics <span></span></button>', 'Lyrics <span></span></button><button id="showStudy" aria-pressed="false" aria-controls="studies">Time-lapses <span></span></button>');
replace('<div id="lines" hidden></div>','<div id="lines" hidden></div><div id="studies" hidden></div>');
replace('</style>', `
#studies{max-height:clamp(178px,27vh,430px);overflow:auto;scrollbar-color:var(--line) transparent}
#studies:not([hidden]){display:grid;grid-template-columns:repeat(2,minmax(0,1fr));column-gap:30px}
#studies button{justify-content:flex-start;gap:15px;min-height:46px;font-size:18px;line-height:1.2;text-align:left;padding:6px 9px;border-bottom:1px solid var(--thin)}
#studies button:hover{background:#22494412}
#studies .stamp{color:var(--teal)}
@media(max-width:765px){#studies:not([hidden]){grid-template-columns:1fr}#studies button{font-size:17px}
.modes{gap:11px}.modes button{letter-spacing:.08em;font-size:10.5px}.modes span{display:none}}
@media(max-width:400px){.modes button{font-size:9.5px}.modes{gap:8px}#browse button{width:30px}}
@media(max-width:355px){.modes button{font-size:9px;letter-spacing:.035em}#browse button{width:27px}}
</style>`);
new Function(source);
fs.writeFileSync(filename,source);

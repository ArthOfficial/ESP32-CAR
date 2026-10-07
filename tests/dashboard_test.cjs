const {chromium}=require('playwright');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const base='http://127.0.0.1:8080';
// Test-only transport data. Never served by preview.mjs or included in the ESP32 sketch.
function sampleState(){return {
  owner:0,armed:false,linked:true,mode:1,status:'ARM TO DRIVE',left:0,right:0,override:false,autoState:0,clients:1,dashboards:1,heap:198400,uptime:125,
  lidar:{valid:true,cm:182,strength:1240,temp:29.4,age:8,bad:0,blocked:false},
  gps:{ready:true,valid:true,warning:'GPS READY',chars:28640,passed:384,failed:0,satellites:9,hdop:1.2,lat:12.9716,lng:77.5946,speed:0,course:42,courseValid:false,age:210},
  nav:{active:false,homeward:false,homeSet:false,homeLat:null,homeLng:null,homeDistance:null,homeBearing:null,destinationSet:false,destLat:null,destLng:null,targetSet:false,targetLat:null,targetLng:null,distance:null,bearing:null},
  test:{running:false,completed:false,id:0,direction:1,duration:0,elapsed:0,power:0},
  settings:{speed:150,autoSpeed:110,turnSpeed:115,stopCm:50,resumeCm:65,obstacleCm:55,openingCm:120,verifyCm:95,goodSamples:5,extraDeg:25,left90Ms:600,right90Ms:600,pauseMs:220,searchMs:6000,leftTrim:100,rightTrim:100,invertLeft:false,invertRight:false,arrivalM:7,courseMinKmh:1.5}
};}
const valueIs=(page,id,value)=>page.waitForFunction(({id,value})=>document.getElementById(id).textContent===value,{id,value});
(async()=>{
  fs.mkdirSync('test-results',{recursive:true});
  const browser=await chromium.launch({headless:true,...(process.env.BROWSER_PATH?{executablePath:process.env.BROWSER_PATH}:{})});
  const page=await browser.newPage(), errors=[];
  page.on('pageerror',e=>errors.push(e.message));
  const source=fs.readFileSync('ESP32Car/Dashboard.h','utf8');
  assert(!source.includes('demoState')&&!source.includes('function simulate'));
  for(const [name,width,height] of [['desktop',1440,1000],['portrait',390,844],['landscape',844,390],['small-landscape',667,375]]){
    await page.setViewportSize({width,height});
    await page.goto(base+'/?demo=1'); // Old URLs must not enable artificial telemetry.
    assert.equal(await page.locator('#distance').textContent(),'—');
    assert.equal(await page.locator('#gpsChars').textContent(),'—');
    assert.equal(await page.locator('#arm').isDisabled(),true);
    assert.equal(await page.locator('#obstacle').isVisible(),false);
    assert.equal(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),true,`${name}: horizontal overflow`);
    if(name.includes('landscape')){
      assert.equal(await page.evaluate(()=>document.documentElement.scrollHeight<=innerHeight+1),true,`${name}: vertical overflow`);
      const l=await page.locator('.throttle').boundingBox(),c=await page.locator('.center').boundingBox(),r=await page.locator('.steering').boundingBox();
      assert(l.x+l.width<=c.x&&c.x+c.width<=r.x);
    }
    await page.screenshot({path:`test-results/${name}-offline-dark.png`,fullPage:true});
  }
  await page.click('#theme');
  assert.equal(await page.locator('html').getAttribute('data-theme'),'light');
  await page.reload();
  assert.equal(await page.locator('html').getAttribute('data-theme'),'light');
  await page.screenshot({path:'test-results/landscape-offline-light.png',fullPage:true});
  await page.click('#theme');await page.click('#menu');
  assert.equal(await page.locator('#testRight').isDisabled(),true);
  assert.equal(await page.locator('#settingsForm input[name]').evaluateAll(inputs=>inputs.every(i=>document.getElementById(i.getAttribute('aria-describedby'))?.textContent.length>30)),true);
  await page.keyboard.press('Escape');

  // All interaction checks exercise the production WebSocket client.
  const live=await browser.newPage({viewport:{width:844,height:390}});
  live.on('pageerror',e=>errors.push(e.message));
  const sample=sampleState(), messages=[];
  let timer, testTimer, peer, tick=1000, sending=true;
  const publish=()=>{if(sending)peer.send(JSON.stringify({...sample,type:'state',tick:tick+=100}));};
  const stop=()=>{clearTimeout(testTimer);sample.armed=false;sample.test.running=false;sample.left=sample.right=0;};
  await live.routeWebSocket('ws://127.0.0.1:81/**',ws=>{
    peer=ws;ws.send(JSON.stringify({type:'hello',id:0,token:123,tick}));
    ws.onMessage(raw=>{
      const m=JSON.parse(raw);messages.push(m);assert.equal(m.token,123);
      if(m.op==='arm')sample.armed=true;
      if(m.op==='stop')stop();
      if(m.op==='mode'){stop();sample.mode=m.value;}
      if(m.op==='input'&&sample.armed&&!sample.test.running){
        sample.left=m.t?m.t*sample.settings.speed:m.s*sample.settings.turnSpeed;
        sample.right=m.t?m.t*sample.settings.speed:-m.s*sample.settings.turnSpeed;
        if(m.t&&m.s<0)sample.left=m.d?0:sample.left*.4;
        if(m.t&&m.s>0)sample.right=m.d?0:sample.right*.4;
      }
      if(m.op==='turnTest'){
        assert(!sample.armed,'No overlapping UI test commands');
        sample.armed=true;Object.assign(sample.test,{running:true,completed:false,id:sample.test.id+1,direction:m.direction,duration:m.ms,elapsed:0,power:sample.settings.turnSpeed});
        testTimer=setTimeout(()=>{sample.armed=false;sample.test.running=false;sample.test.completed=true;sample.test.elapsed=m.ms;publish();},m.ms);
      }
      if(m.op==='settings'){
        Object.assign(sample.settings,m.value);
        if('turnSpeed'in m.value)sample.test.completed=false;
        ws.send(JSON.stringify({type:'notice',ok:true,message:'Settings applied (until restart)'}));
      }
      if(m.op==='homeSet')Object.assign(sample.nav,{homeSet:true,homeLat:sample.gps.lat,homeLng:sample.gps.lng});
      if(m.op==='destination')Object.assign(sample.nav,{destinationSet:true,destLat:m.lat,destLng:m.lng});
      publish();
    });
    timer=setInterval(publish,100);
    ws.onClose(()=>{clearInterval(timer);clearTimeout(testTimer);});
  });
  await live.goto(base);await valueIs(live,'arm','Arm motors');await live.click('#arm');
  await live.waitForFunction(()=>!document.querySelector('[data-control=forward]').disabled);
  await live.keyboard.down('w');await live.keyboard.down('a');
  await valueIs(live,'motorReadout','PWM L 60 / R 150');
  await live.keyboard.up('a');await live.keyboard.up('w');
  await valueIs(live,'motorReadout','PWM L 0 / R 0');
  await live.keyboard.down('w');await live.keyboard.down('ArrowUp');await live.keyboard.up('w');
  await valueIs(live,'motorReadout','PWM L 150 / R 150');await live.keyboard.up('ArrowUp');
  const cdp=await live.context().newCDPSession(live);
  const f=await live.locator('[data-control=forward]').boundingBox(),r=await live.locator('[data-control=right]').boundingBox();
  const a={x:f.x+f.width/2,y:f.y+f.height/2,id:1},b={x:r.x+r.width/2,y:r.y+r.height/2,id:2};
  await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[a]});
  await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[a,b]});
  await valueIs(live,'motorReadout','PWM L 150 / R 60');
  await cdp.send('Input.dispatchTouchEvent',{type:'touchEnd',touchPoints:[a]});
  await cdp.send('Input.dispatchTouchEvent',{type:'touchCancel',touchPoints:[]});
  await valueIs(live,'motorReadout','PWM L 0 / R 0');
  await live.click('#menu');await valueIs(live,'arm','Arm motors');await live.click('#testRight');
  assert.equal(await live.locator('#testRepeat').isDisabled(),true);
  await valueIs(live,'testStatus','COMPLETE — ENTER OBSERVED ANGLE');
  await live.fill('#observedAngle','72');await valueIs(live,'suggestedMs','750 ms');
  await live.click('#useTurn');await valueIs(live,'appliedTurn','600 / 750 ms');
  assert.match(await live.locator('#calibrationCode').inputValue(),/car.cfg.right90Ms = 750;/);
  await live.click('#testRepeat');await valueIs(live,'testStatus','COMPLETE — ENTER OBSERVED ANGLE');
  assert.equal(messages.filter(m=>m.op==='turnTest').length,2);
  assert.equal(messages.filter(m=>m.op==='turnTest').at(-1).ms,600);
  await live.fill('#testMs','400');await live.click('#testLeft');await valueIs(live,'testStatus','COMPLETE — ENTER OBSERVED ANGLE');
  await live.fill('#observedAngle','90');await live.click('#useTurn');await valueIs(live,'appliedTurn','400 / 750 ms');
  await live.fill('#observedAngle','0');assert.equal(await live.locator('#useTurn').isDisabled(),true);
  await live.locator('#rotationSection').scrollIntoViewIfNeeded();
  await live.screenshot({path:'test-results/rotation-test-transport-mock.png',fullPage:true});
  await live.fill('#testMs','2000');await live.click('#testRight');await valueIs(live,'testStatus','RUNNING — ANGLE UNMEASURED');
  await live.keyboard.press('Escape');await valueIs(live,'arm','Arm motors');
  assert.equal(sample.test.running,false,'Closing a running rotation test stops it');
  await live.click('#menu');await live.click('[data-op=homeSet]');await valueIs(live,'homeStatus','SET');
  await live.fill('#latitude','12.974');await live.fill('#longitude','77.596');
  await live.locator('#destinationForm button[type=submit]').click();await valueIs(live,'destinationPosition','12.974000, 77.596000');
  await live.keyboard.press('Escape');await live.click('#arm');
  await live.keyboard.down('w');await live.waitForTimeout(280);await live.keyboard.up('w');
  await valueIs(live,'motorReadout','PWM L 0 / R 0');assert(messages.filter(m=>m.op==='input'&&m.t===1).length>=2);
  await live.keyboard.press('Space');await valueIs(live,'arm','Arm motors');
  for(let i=1;i<messages.length;i++)assert(messages[i].seq>messages[i-1].seq);
  Object.assign(sample.lidar,{valid:false,cm:null,temp:null,strength:null});
  Object.assign(sample.gps,{valid:false,ready:false,lat:null,lng:null,speed:null,course:null,satellites:null,hdop:null,age:null});
  publish();await valueIs(live,'distance','—');await valueIs(live,'gpsQuality','— / —');await valueIs(live,'lidarTemp','— °C');
  assert.equal(await live.locator('#obstacle').isVisible(),false);
  sending=false;clearInterval(timer);await live.waitForFunction(()=>document.querySelector('#connection').textContent.includes('OFFLINE'));
  await valueIs(live,'gpsChars','—');await valueIs(live,'appliedTurn','—');
  assert.equal(await live.locator('[data-control=forward]').isDisabled(),true);
  assert.equal(await live.locator('.pressed').count(),0);
  assert.deepEqual(errors,[]);await browser.close();
  console.log('PASS: live-only/no demo, null/stale telemetry, dark/light persistence, responsive controls, multitouch, rotation test/repeat/calibration/export/stop, config help, GPS entry, heartbeat/deadman UI');
})().catch(e=>{console.error(e);process.exit(1);});

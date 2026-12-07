#pragma once
#include <Arduino.h>

const char DASHBOARD[] PROGMEM = R"rkchat(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<title>RK Chat | Local Messenger</title>
<style>
:root {
  color-scheme:light;
  --green:#086b55;
  --accent:#12866a;
  --ink:#203831;
  --muted:#667b73;
  --line:#e2ebe6;
  --paper:#fff;
  --chat:#edf3ee;
  --mine:#d9f6e7
}
* {
  box-sizing:border-box
}
body {
  margin:0;
  background:linear-gradient(135deg,#b8ded1,#eaf2ef 65%);
  color:var(--ink);
  font:15px/1.45 -apple-system,BlinkMacSystemFont,'Segoe UI',Arial,sans-serif;
  height:100vh;
  height:100dvh;
  display:grid;
  place-items:center;
  padding:20px
}
button,input,textarea {
  font:inherit
}
button {
  cursor:pointer;
  border:0
}
button:focus-visible,input:focus-visible,textarea:focus-visible {
  outline:2px solid #178970;
  outline-offset:2px
}
button:disabled {
  opacity:.5;
  cursor:not-allowed
}
.app {
  width:min(1200px,100%);
  height:100%;
  max-height:900px;
  display:grid;
  grid-template-columns:320px minmax(0,1fr);
  overflow:hidden;
  border-radius:22px;
  border:1px solid #ffffffb0;
  background:#ffffffdd;
  box-shadow:0 20px 80px #215c4930;
  backdrop-filter:blur(15px)
}
.side,.main {
  display:flex;
  flex-direction:column;
  min-height:0;
  min-width:0
}
.side {
  border-right:1px solid var(--line);
  background:#ffffffef
}
.brand {
  padding:22px 19px 17px;
  display:flex;
  align-items:center;
  gap:12px
}
.logo,.avatar {
  display:grid;
  place-items:center;
  flex:none;
  border-radius:50%;
  font-weight:700;
  background:#d7eee5;
  color:var(--green);
  width:43px;
  height:43px
}
.logo {
  background:var(--green);
  color:white;
  border-radius:14px;
  width:48px;
  height:48px;
  font-size:19px
}
.brand h1,.room h2 {
  margin:0;
  font-size:19px;
  line-height:1.2
}
.sub {
  font-size:12px;
  color:var(--muted);
  margin-top:4px
}
.search-wrap {
  padding:0 16px 15px
}
.search {
  width:100%;
  border:1px solid var(--line);
  border-radius:12px;
  background:#f2f6f4;
  padding:11px 13px;
  color:var(--ink)
}
.section-label {
  font-size:11px;
  letter-spacing:.09em;
  text-transform:uppercase;
  color:var(--muted);
  padding:8px 19px;
  font-weight:700
}
.room-item {
  display:flex;
  align-items:center;
  gap:12px;
  text-align:left;
  background:#e7f4ed;
  border:1px solid #dcece3;
  border-radius:13px;
  padding:13px;
  margin:4px 10px;
  width:calc(100% - 20px);
  color:var(--ink)
}
.room-item:hover {
  background:#dcf0e5
}
.room-item[hidden] {
  display:none
}
.room-copy {
  flex:1;
  min-width:0
}
.room-copy strong {
  display:block
}
.preview {
  overflow:hidden;
  text-overflow:ellipsis;
  white-space:nowrap;
  font-size:12px;
  color:var(--muted);
  margin-top:4px
}
.side-bottom {
  margin-top:auto;
  padding:17px;
  border-top:1px solid var(--line)
}
.profile {
  display:flex;
  align-items:center;
  gap:10px;
  margin-bottom:14px
}
.profile .avatar {
  width:38px;
  height:38px
}
.profile-info {
  flex:1;
  min-width:0
}
.name-input {
  display:block;
  width:100%;
  border:1px solid var(--line);
  border-radius:8px;
  padding:7px 8px;
  background:white;
  color:var(--ink);
  font-size:14px
}
.tiny {
  font-size:11px;
  color:var(--muted)
}
.network {
  display:flex;
  align-items:center;
  gap:7px;
  font-size:12px;
  color:var(--muted)
}
.dot {
  width:8px;
  height:8px;
  border-radius:50%;
  background:#aab9b1;
  display:inline-block;
  flex:none
}
.dot.good {
  background:#16a36c
}
.room {
  display:flex;
  align-items:center;
  gap:11px;
  padding:16px 21px;
  background:#fffffff5;
  border-bottom:1px solid var(--line);
  min-height:77px
}
.room .avatar {
  background:var(--green);
  color:white
}
.room h2 {
  font-size:16px
}
.room-text {
  min-width:0;
  flex:1
}
.status {
  font-size:12px;
  color:var(--muted);
  white-space:nowrap;
  display:flex;
  align-items:center;
  gap:6px
}
.back {
  display:none
}
.icon-btn {
  background:transparent;
  color:var(--green);
  width:42px;
  height:42px;
  border-radius:50%;
  display:grid;
  place-items:center;
  flex:none;
  font-size:22px
}
.icon-btn:hover {
  background:#e7f2eb
}
.chat {
  min-height:0;
  flex:1;
  overflow-y:auto;
  padding:22px clamp(14px,5vw,56px);
  display:flex;
  flex-direction:column;
  gap:9px;
  background-color:var(--chat);
  background-image:radial-gradient(#91b4a52b 1px,transparent 1px);
  background-size:20px 20px;
  overscroll-behavior:contain
}
.notice {
  align-self:center;
  max-width:95%;
  text-align:center;
  background:#ffffffcb;
  border:1px solid #dce8df;
  color:#60776a;
  font-size:11px;
  padding:8px 12px;
  border-radius:10px;
  margin:0 0 12px
}
.empty {
  margin:auto;
  text-align:center;
  color:var(--muted);
  font-size:14px
}
.bubble {
  max-width:min(78%,600px);
  align-self:flex-start;
  background:white;
  border-radius:4px 15px 15px 15px;
  padding:9px 12px 7px;
  box-shadow:0 2px 6px #163b2510;
  overflow-wrap:anywhere
}
.bubble.own {
  align-self:flex-end;
  background:var(--mine);
  border-radius:15px 4px 15px 15px
}
.sender {
  font-size:12px;
  font-weight:700;
  color:var(--green);
  margin-bottom:3px
}
.body {
  white-space:pre-wrap;
  line-height:1.45
}
.meta {
  display:flex;
  justify-content:flex-end;
  gap:7px;
  color:var(--muted);
  font-size:10px;
  margin-top:4px;
  white-space:nowrap
}
.composer-area {
  background:#ffffffef;
  border-top:1px solid var(--line);
  padding:10px 16px max(10px,env(safe-area-inset-bottom));
  position:relative
}
.composer {
  display:flex;
  align-items:flex-end;
  gap:8px
}
.composer textarea {
  resize:none;
  min-width:0;
  flex:1;
  min-height:44px;
  max-height:100px;
  height:44px;
  padding:11px 14px;
  border:1px solid var(--line);
  border-radius:22px;
  background:#f6f8f7;
  color:var(--ink);
  font-size:16px
}
.send {
  background:var(--green);
  color:white;
  width:46px;
  height:46px;
  border-radius:50%;
  display:grid;
  place-items:center;
  flex:none
}
.send:hover {
  background:#075443
}
.error {
  font-size:12px;
  color:#a72c36;
  margin:6px 0 0;
  padding-left:10px
}
.error:empty {
  display:none
}
.emoji-panel {
  position:absolute;
  bottom:100%;
  left:15px;
  background:white;
  border:1px solid var(--line);
  border-radius:14px;
  box-shadow:0 6px 25px #123a2820;
  padding:10px;
  display:grid;
  grid-template-columns:repeat(5,1fr);
  gap:4px;
  z-index:2
}
.emoji-panel[hidden] {
  display:none
}
.emoji-panel button {
  background:#f2f7f4;
  font-size:24px;
  border-radius:7px;
  padding:6px
}
.mobile-note {
  display:none
}
.no-results {
  padding:12px 20px;
  color:var(--muted);
  font-size:13px
}
.no-results[hidden] {
  display:none
}
@media(max-width:700px) {
  body {
    padding:0
  }
  .app {
    height:100%;
    max-height:none;
    width:100%;
    border-radius:0;
    border:0;
    grid-template-columns:1fr
  }
  .side {
    display:none;
    border:0
  }
  .main {
    display:flex
  }
  .app.show-list .side {
    display:flex
  }
  .app.show-list .main {
    display:none
  }
  .back {
    display:grid
  }
  .room {
    padding:10px 12px;
    gap:8px;
    min-height:66px
  }
  .room .avatar {
    width:38px;
    height:38px
  }
  .chat {
    padding:16px 13px
  }
  .bubble {
    max-width:86%
  }
  .status {
    font-size:11px
  }
  .composer-area {
    padding-left:7px;
    padding-right:9px
  }
  .mobile-note {
    display:block
  }
}
.receipt {
  display:inline-flex;
  align-items:center;
  line-height:1;
  color:#81918b
}
.receipt.read {
  color:#2196f3
}
.receipt svg {
  display:block;
  width:17px;
  height:13px
}
[hidden] {
  display:none!important
}
.auth {
  width:min(440px,100%);
  padding:32px;
  border:1px solid #fff;
  border-radius:25px;
  background:#ffffffed;
  box-shadow:0 20px 80px #215c4930
}
.auth .logo {
  margin-bottom:20px
}
.auth h1 {
  font-size:28px;
  margin:0
}
.auth p {
  color:var(--muted)
}
.auth form {
  display:grid;
  gap:12px;
  margin-top:24px
}
.auth label {
  display:grid;
  gap:6px;
  font-size:13px;
  font-weight:600
}
.auth input {
  width:100%;
  padding:12px;
  border:1px solid var(--line);
  border-radius:12px;
  font-size:16px
}
.primary {
  background:var(--green);
  color:#fff;
  border-radius:12px;
  padding:12px 15px;
  font-weight:650
}
.link {
  color:var(--green);
  background:transparent;
  padding:9px;
  text-decoration:underline
}
.auth .error {
  padding:0
}
.rooms {
  overflow-y:auto;
  min-height:0;
  flex:1
}
.room-item {
  background:transparent;
  border-color:transparent
}
.room-item.active {
  background:#e7f4ed;
  border-color:#dcece3
}
.room-item .badge {
  border-radius:20px;
  background:var(--accent);
  color:#fff;
  font-size:11px;
  padding:3px 7px
}
.room-item .avatar {
  position:relative
}
.avatar .dot {
  position:absolute;
  right:0;
  bottom:0;
  border:2px solid white;
  width:12px;
  height:12px
}
.room-item small {
  display:block;
  color:var(--muted);
  font-size:11px
}
.profile-info strong {
  display:block;
  overflow:hidden;
  text-overflow:ellipsis
}
.side-bottom {
  margin-top:0
}
.logout {
  background:#eef5f1;
  color:var(--green);
  padding:8px 12px;
  border-radius:9px;
  font-size:12px
}
.profile {
  margin-bottom:8px
}
.room-text .sub {
  min-height:17px
}
.auth .tiny {
  font-size:12px
}
@media(max-width:700px) {
  .auth {
    width:calc(100% - 30px);
    padding:24px
  }
  .app:not(.show-list) .side {
    display:none
  }
}
</style>
</head>
<body>
<section class="auth" id="authPanel">
  <div class="logo">RK</div>
  <h1 id="authTitle">Welcome to RK Chat</h1>
  <p id="authHint">Sign in to your local messaging account.</p>

  <form id="authForm">
    <label id="displayField" hidden>Display name<input id="display" maxlength="32" autocomplete="nickname"></label>
    <label>Username<input id="username" minlength="3" maxlength="24" pattern="[A-Za-z0-9_]+" autocapitalize="none" autocomplete="username" required></label>
    <label>Password<input id="password" type="password" minlength="8" maxlength="72" autocomplete="current-password" required></label>
    <button class="primary" id="authSubmit">Sign in</button>
    <p class="error" id="authError" role="alert"></p>
  </form>

  <button class="link" id="switchAuth">Create an account</button>
  <p class="tiny">Local network only. HTTP is not encrypted. Use a unique test password, not your email or banking password.</p>
</section>
<div class="app show-list" id="app" hidden>
  <aside class="side" aria-label="Conversations">
    <div class="brand">
      <div class="logo">RK</div>
      <div>
        <h1>RK Chat</h1>
        <div class="sub">Connecting beyond the internet</div>
      </div>
    </div>

    <div class="search-wrap">
      <input class="search" id="search" type="search" placeholder="Search contacts or chats" aria-label="Search conversations">
    </div>
    <div class="section-label">Conversations</div>
    <div class="rooms" id="rooms"></div>

    <div class="side-bottom">
      <div class="profile">
        <span class="avatar" id="profileAvatar">RK</span>
        <div class="profile-info">
          <strong id="profileName"></strong>
          <span class="tiny" id="profileUser"></span>
        </div>
        <button class="logout" id="logout">Log out</button>
      </div>
      <div class="network">
        <span class="dot" id="sideDot"></span>
        <span id="networkText">Connecting...</span>
      </div>
      <p class="tiny">Accounts saved on ESP32. Recent messages reset on reboot.</p>
    </div>
  </aside>

  <main class="main">
    <header class="room">
      <button class="icon-btn back" id="back" aria-label="Back to conversations">&#8592;</button>
      <span class="avatar" id="roomAvatar">G</span>
      <div class="room-text">
        <h2 id="roomTitle">General chat</h2>
        <div class="sub" id="roomSub">Connecting...</div>
      </div>
      <span class="status">
        <span class="dot" id="statusDot"></span>
        <span id="status">Connecting</span>
      </span>
    </header>

    <div class="chat" id="chat" role="log" aria-label="Messages">
      <p class="empty">Loading conversation...</p>
    </div>

    <div class="composer-area">
      <div class="emoji-panel" id="emojiPanel" hidden></div>
      <form class="composer" id="form">
        <button type="button" class="icon-btn" id="emojiButton" aria-label="Choose emoji">&#9786;</button>
        <textarea id="message" rows="1" maxlength="160" placeholder="Type a message" aria-label="Message" required></textarea>
        <button class="send" id="send" type="submit" aria-label="Send message">
          <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">
            <path d="m22 2-7 20-4-9-9-4 20-7Z"/>
            <path d="M22 2 11 13"/>
          </svg>
        </button>
      </form>
      <p class="error" id="error" role="alert"></p>
    </div>
  </main>
</div>
<script>
const $=id=>document.getElementById(id), chat=$('chat'), message=$('message');
let token='', me=null, room=-1, state=null, registerMode=false, epoch=0, polling=false, signature='', lastTyping=0, typingTimer=null;
const nodes=new Map();
function storeToken(t) {
  try {
    sessionStorage.setItem('rk_v2_token',t)
  } catch(e) {
  }
}
function loadToken() {
  try {
    return sessionStorage.getItem('rk_v2_token')||''
  } catch(e) {
    return ''
  }
}
function el(tag,cls,text) {
  const n=document.createElement(tag);
  if(cls)n.className=cls;
  if(text!==undefined)n.textContent=text;
  return n
}
function initials(s) {
  return (s||'?').trim().slice(0,2).toUpperCase()
}
async function api(path,body,session=token) {
  const opts= {
    cache:'no-store',
    headers: {
    }
  };
  if(session)opts.headers.Authorization='Bearer '+session;
  if(body!==undefined) {
    opts.method='POST';
    opts.body=new URLSearchParams(body)
  }
  const response=await fetch(path,opts);
  let data;
  try {
    data=await response.json()
  } catch(e) {
    throw new Error('Invalid server response')
  }
  if(!response.ok) {
    const err=new Error(data.error||'Request failed');
    err.code=response.status;
    throw err
  }
  return data
}
function authMode(next) {
  registerMode=next;
  $('displayField').hidden=!next;
  $('display').required=next;
  $('authTitle').textContent=next?'Create your account':'Welcome to RK Chat';
  $('authHint').textContent=next?'Choose a unique username to start messaging.':'Sign in to your local messaging account.';
  $('authSubmit').textContent=next?'Create account':'Sign in';
  $('switchAuth').textContent=next?'Already registered? Sign in':'Create an account';
  $('password').autocomplete=next?'new-password':'current-password';
  $('authError').textContent=''
}
$('switchAuth').onclick=()=>authMode(!registerMode);
function enter(t,user) {
  epoch++;
  token=t;
  storeToken(t);
  me=user;
  room=-1;
  state=null;
  signature='';
  nodes.clear();
  $('password').value='';
  $('authPanel').hidden=true;
  $('app').hidden=false;
  $('app').classList.add('show-list');
  $('profileName').textContent=user.name;
  $('profileUser').textContent='@'+user.username;
  $('profileAvatar').textContent=initials(user.name);
  $('rooms').replaceChildren();
  chat.replaceChildren(el('p','empty','Loading conversation...'));
  message.value='';
  $('error').textContent='';
  $('search').value='';
  $('status').textContent='Connecting';
  refresh()
}
function leave(reason='') {
  epoch++;
  token='';
  storeToken('');
  me=null;
  state=null;
  room=-1;
  signature='';
  nodes.clear();
  clearTimeout(typingTimer);
  $('app').hidden=true;
  $('authPanel').hidden=false;
  $('password').value='';
  authMode(false);
  $('authError').textContent=reason
}
$('authForm').onsubmit=async e=> {
  e.preventDefault();
  $('authSubmit').disabled=true;
  $('authError').textContent='';
  try {
    const data=await api(registerMode?'/api/register':'/api/login', {
      username:$('username').value.trim(),name:$('display').value.trim(),password:$('password').value
    },'');
    enter(data.token,data.user)
  } catch(err) {
    $('authError').textContent=err.message
  } finally {
    $('authSubmit').disabled=false
  }
};
$('logout').onclick=async()=> {
  const old=token;
  leave();
  try {
    await api('/api/logout', {
    },old)
  } catch(e) {
  }
};
function connection(ok,devices) {
  $('status').textContent=ok?'Online':'Offline';
  $('statusDot').classList.toggle('good',ok);
  $('sideDot').classList.toggle('good',ok);
  $('networkText').textContent=ok?'RK_Chat · '+devices+' Wi-Fi device'+(devices===1?'':'s'):'ESP32 disconnected'
}
function selectedContact() {
  return state&&state.contacts.find(c=>c.id===room)
}
function header() {
  const contact=selectedContact();
  $('roomTitle').textContent=room===-1?'General chat':(contact?contact.name:'Private chat');
  $('roomAvatar').textContent=room===-1?'G':initials(contact&&contact.name);
  $('roomSub').textContent=state&&state.typing.length?state.typing.join(', ')+' typing…':room===-1?'Shared conversation · '+(state?state.devices:0)+' Wi-Fi devices':contact?(contact.online?'Online':'Offline')+' · @'+contact.username:'Loading...'
}
function drawRooms() {
  if(!state)return;
  const q=$('search').value.trim().toLowerCase(),
  list=[ {
    id:-1,
    name:'General chat',
    username:'',
    preview:state.groupPreview,
    unread:state.groupUnread,
    online:true
  },
  ...state.contacts];
  $('rooms').replaceChildren();
  for(const c of list) {
    if(![c.name,c.username,c.preview].join(' ').toLowerCase().includes(q))continue;
    const b=el('button','room-item'+(c.id===room?' active':''));
    b.type='button';
    const a=el('span','avatar',c.id===-1?'G':initials(c.name));
    if(c.id!==-1)a.append(el('span','dot'+(c.online?' good':'')));
    const copy=el('span','room-copy');
    copy.append(el('strong','',c.name),el('small','',c.id===-1?'Group conversation':'@'+c.username+' · '+(c.online?'Online':'Offline')),el('span','preview',c.preview));
    b.append(a,copy);
    if(c.unread)b.append(el('span','badge',String(c.unread)));
    b.onclick=()=>selectRoom(c.id);
    $('rooms').append(b)
  }
  if(!$('rooms').children.length)$('rooms').append(el('p','no-results','No matching conversations.'))
}
function selectRoom(id) {
  if(room!==id) {
    const old=room;
    api('/api/typing', {
      room:old,active:0
    }).catch(()=> {
    });
    clearTimeout(typingTimer);
    lastTyping=0;
    room=id;
    epoch++;
    signature='';
    nodes.clear();
    message.value='';
    $('error').textContent='';
    chat.replaceChildren(el('p','empty','Loading conversation...'));
    if(state)state= {
      ...state,
      typing:[],
      messages:[]
    }
  }
  $('app').classList.remove('show-list');
  header();
  drawRooms();
  refresh()
}
$('back').onclick=()=> {
  $('app').classList.add('show-list');
  refresh()
};
$('search').oninput=drawRooms;
function timeLabel(sec) {
  sec=Number(sec)||0;
  return '+'+[Math.floor(sec/3600),
  Math.floor(sec%3600/60),
  sec%60].map(n=>String(n).padStart(2,'0')).join(':')
}
function receipt(m) {
  const n=el('span','receipt'+(m.read?' read':''),m.read||m.delivered?'✓✓':'✓');
  n.title=m.read?(room===-1?'Viewed by at least one member':'Viewed by recipient'):m.delivered?'Delivered to another browser':'Sent to ESP32';
  n.setAttribute('aria-label',n.title);
  return n
}
function render(items,boot) {
  const next=JSON.stringify([boot,room,items.map(m=>[m.id,m.from,m.sender,m.message,m.time,m.delivered,m.read])]);
  if(next===signature)return;
  const oldTop=chat.scrollTop,
  atBottom=!signature||chat.scrollHeight-oldTop-chat.clientHeight<90;
  signature=next;
  nodes.clear();
  chat.replaceChildren(el('div','notice',room===-1?'General chat · Visible to all signed-in users.':'Private conversation · Access controlled, not end-to-end encrypted.'));
  if(!items.length)chat.append(el('p','empty','No messages yet. Say hello!'));
  for(const m of items) {
    const own=m.from===me.id,
    b=el('article','bubble'+(own?' own':''));
    if(!own)b.append(el('div','sender',m.sender));
    b.append(el('div','body',m.message));
    const meta=el('div','meta');
    meta.append(el('span','',timeLabel(m.time)));
    if(own)meta.append(receipt(m));
    b.append(meta);
    chat.append(b);
    nodes.set(m.id,b)
  }
  chat.scrollTop=atBottom?chat.scrollHeight:oldTop
}
function visible(node) {
  if(document.visibilityState!=='visible'||!chat.getClientRects().length||!node)return false;
  const c=chat.getBoundingClientRect(),
  r=node.getBoundingClientRect();
  return r.bottom>Math.max(c.top,0)&&r.top<Math.min(c.bottom,innerHeight)&&r.right>0&&r.left<innerWidth
}
async function acknowledge(data,selected,version,session) {
  const delivered=[],
  read=[];
  for(const m of data.messages) {
    if(m.from===me.id)continue;
    if(!m.myDelivered)delivered.push(m.id);
    if(!m.myRead&&visible(nodes.get(m.id)))read.push(m.id)
  }
  if((delivered.length||read.length)&&version===epoch)await api('/api/receipts', {
    boot:data.boot,room:selected,delivered:delivered.join(','),read:read.join(',')
  },session)
}
async function refresh() {
  if(!token||!me||polling)return;
  polling=true;
  const version=epoch,
  selected=room,
  session=token;
  try {
    const data=await api('/api/state?room='+selected,undefined,session);
    if(version!==epoch)return;
    state=data;
    connection(true,data.devices);
    header();
    drawRooms();
    render(data.messages,data.boot);
    try {
      await acknowledge(data,selected,version,session)
    } catch(e) {
      if(e.code===401)throw e
    }
  } catch(err) {
    if(version===epoch) {
      if(err.code===401)leave(err.message);
      else connection(false,0)
    }
  } finally {
    polling=false;
    if(version!==epoch&&token)refresh()
  }
}
setInterval(refresh,1500);
document.addEventListener('visibilitychange',()=> {
  if(!document.hidden)refresh()
});
$('form').onsubmit=async e=> {
  e.preventDefault();
  const text=message.value.trim();
  if(!text||!token)return;
  const version=epoch,
  selected=room,
  session=token;
  $('send').disabled=true;
  $('error').textContent='';
  try {
    await api('/api/messages', {
      room:selected,message:text
    },session);
    if(epoch===version) {
      message.value='';
      clearTimeout(typingTimer);
      refresh()
    }
  } catch(err) {
    if(epoch===version) {
      if(err.code===401)leave(err.message);
      else $('error').textContent=err.message
    }
  } finally {
    $('send').disabled=false
  }
};
message.addEventListener('input',()=> {
  if(!token)return;const active=message.value.trim()?1:0, now=Date.now(), selected=room,session=token;if(!active||now-lastTyping>1100) {
    lastTyping=now;api('/api/typing', {
      room:selected,active
    },session).catch(()=> {
    })
  }
  clearTimeout(typingTimer);if(active)typingTimer=setTimeout(()=>api('/api/typing', {
    room:selected,active:0
  },session).catch(()=> {
  }),2500)
});
message.addEventListener('keydown',e=> {
  if(e.key==='Enter'&&!e.shiftKey&&!e.isComposing&&matchMedia('(min-width:701px)').matches) {
    e.preventDefault();$('form').requestSubmit()
  }
});
const emojis=['😀','😂','😊','😍','👍','❤️','🔥','🎉','🙏','🤝','👋','😎','🤔','💯','✨','✅','😅','🙌','🚀','💬'];
for(const emoji of emojis) {
  const b=el('button','',emoji);
  b.type='button';
  b.onclick=()=> {
    const a=message.selectionStart,
    z=message.selectionEnd;
    const value=message.value.slice(0,a)+emoji+message.value.slice(z);
    if(value.length<=160) {
      message.value=value;
      message.focus();
      message.setSelectionRange(a+emoji.length,a+emoji.length);
      message.dispatchEvent(new Event('input'))
    }
    $('emojiPanel').hidden=true
  };
  $('emojiPanel').append(b)
}
$('emojiButton').onclick=()=> {
  $('emojiPanel').hidden=!$('emojiPanel').hidden
};
(async()=> {
  const saved=loadToken();if(!saved)return;try {
    const data=await api('/api/state?room=-1',undefined,saved);enter(saved,data.me)
  } catch(e) {
    storeToken('');if(e.code===401)$('authError').textContent='Please sign in again.'
  }
})();
</script>
</body>
</html>
)rkchat";

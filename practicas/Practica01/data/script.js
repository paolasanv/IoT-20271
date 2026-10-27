// =====================================================================
// Panel de control ESP32 - Práctica 01
// Recibe lecturas del ESP32 por WebSocket y le envía comandos para los LEDs.
//
// Mensajes ESP32 -> navegador (JSON):
//   Lecturas: {"t":25.0,"h":60.0,"pot":1.65,"ldr":0.80}   (t y h pueden ser null)
//   Estado:   {"pwm":128,"dac":0,"leds":[1,0,1]}
//
// Mensajes navegador -> ESP32 (texto plano):
//   pwm:<0-255>   dac:<0-255>   led:<0-2>:<0|1>
// =====================================================================

// Dirección del WebSocket: toma automáticamente la IP del ESP32 desde la URL. Puerto 81.
var gateway = `ws://${window.location.hostname}:81/`;

// Instancia del socket (se crea en connect()).
var websocket;

// Temporizador para reintentar la conexión si se pierde.
var reconnectTimer = null;

// Momento (ms) en que llegó la última lectura; sirve para detectar "sin datos".
var lastDataTime = 0;

// Atajo para buscar elementos por id.
function $(id) { return document.getElementById(id); }

// ---------------------------------------------------------------------
// Constantes de los medidores
// ---------------------------------------------------------------------
var VREF = 3.3;               // Voltaje máximo del ADC del ESP32
var RING_ARC = 245;           // Largo del arco del anillo (75 % de 2π·52, ver style.css)
var HISTORY_SIZE = 60;        // Muestras guardadas por gráfica (60 x 0.5 s = 30 s)

var samples = { pot: [], ldr: [] };   // Últimos valores de cada sensor

// ---------------------------------------------------------------------
// Estado de la conexión
// ---------------------------------------------------------------------
// state: "connecting" | "online" | "stale" | "offline"
function setStatus(state, text) {
  $('status').setAttribute('data-state', state);
  $('statusText').textContent = text;
}

// ---------------------------------------------------------------------
// Conexión WebSocket con reconexión automática
// ---------------------------------------------------------------------
function connect() {
  setStatus('connecting', 'Conectando…');
  websocket = new WebSocket(gateway);

  // Conexión abierta
  websocket.onopen = function() {
    clearTimeout(reconnectTimer);
    setStatus('online', 'Conectado');
  };

  // Conexión cerrada o fallida: se reintenta cada 2 segundos
  websocket.onclose = function() {
    setStatus('offline', 'Sin conexión, reintentando…');
    clearTimeout(reconnectTimer);
    reconnectTimer = setTimeout(connect, 2000);
  };

  // Llega un mensaje del ESP32
  websocket.onmessage = function(event) {
    var data = JSON.parse(event.data);
    if ('pot' in data) applyReadings(data);   // Mensaje de lecturas
    if ('pwm' in data) applyState(data);      // Mensaje de estado de los LEDs
  };
}

// Envía un comando al ESP32 solo si el socket está abierto.
function send(msg) {
  if (websocket && websocket.readyState === WebSocket.OPEN) {
    websocket.send(msg);
  }
}

// Envía como máximo un comando cada 50 ms por control, pero siempre manda
// el último valor. Así el slider no satura al ESP32 mientras se arrastra.
var sendTimers = {};
var sendPending = {};
function sendThrottled(key, msg) {
  if (sendTimers[key]) {            // Ya se envió hace poco: se guarda el más reciente
    sendPending[key] = msg;
    return;
  }
  send(msg);
  sendTimers[key] = setTimeout(function() {
    sendTimers[key] = null;
    if (sendPending[key]) {
      var m = sendPending[key];
      sendPending[key] = null;
      sendThrottled(key, m);
    }
  }, 50);
}

// ---------------------------------------------------------------------
// Lecturas de sensores
// ---------------------------------------------------------------------
function clamp(x, lo, hi) { return Math.min(hi, Math.max(lo, x)); }

// Dibuja el avance de un anillo (value en volts, de 0 a 3.3).
function setRing(id, volts) {
  var fraction = clamp(volts / VREF, 0, 1);
  $(id).style.strokeDasharray = (fraction * RING_ARC) + ' 327';
}

// Agrega una muestra a la historia y redibuja la gráfica de líneas.
function pushHistory(key, volts, polylineId) {
  var list = samples[key];
  list.push(volts);
  if (list.length > HISTORY_SIZE) list.shift();

  var points = list.map(function(v, i) {
    var x = i * (200 / (HISTORY_SIZE - 1));            // Eje X: ancho 200 del viewBox
    var y = 44 - clamp(v / VREF, 0, 1) * 40;           // Eje Y: 0 V abajo, 3.3 V arriba
    return x.toFixed(1) + ',' + y.toFixed(1);
  });
  $(polylineId).setAttribute('points', points.join(' '));
}

function applyReadings(d) {
  lastDataTime = Date.now();
  setStatus('online', 'Conectado');

  // Temperatura y humedad (null mientras el DHT11 no tenga una lectura válida)
  if (d.t === null || d.h === null) {
    $('temp_val').textContent = '--';
    $('hum_val').textContent = '--';
  } else {
    $('temp_val').textContent = d.t.toFixed(1);
    $('hum_val').textContent = d.h.toFixed(1);
    $('tempMarker').style.left = clamp(d.t / 50 * 100, 0, 100) + '%';   // Escala 0-50 °C
    $('humFill').style.width = clamp(d.h, 0, 100) + '%';
  }

  // Potenciómetro
  $('pot_val').textContent = d.pot.toFixed(2);
  setRing('potRing', d.pot);
  pushHistory('pot', d.pot, 'potSpark');

  // Fotorresistencia
  $('ldr_val').textContent = d.ldr.toFixed(2);
  setRing('ldrRing', d.ldr);
  pushHistory('ldr', d.ldr, 'ldrSpark');
}

// Si pasan más de 5 s sin lecturas con el socket abierto, se avisa en el indicador.
setInterval(function() {
  var open = websocket && websocket.readyState === WebSocket.OPEN;
  if (open && lastDataTime && Date.now() - lastDataTime > 5000) {
    setStatus('stale', 'Conectado, sin lecturas');
  }
}, 1000);

// ---------------------------------------------------------------------
// Reguladores de brillo (PWM y DAC)
// ---------------------------------------------------------------------
// Actualiza número, relleno de la barra y brillo de la lámpara de un regulador.
function paintDimmer(prefix, value) {
  $(prefix + 'Out').textContent = value;
  $(prefix + 'Slider').style.setProperty('--p', (value / 255 * 100) + '%');
  $(prefix + 'Bulb').style.setProperty('--glow', value / 255);
}

// Conecta un slider: al moverlo se actualiza la pantalla y se manda el comando.
function bindDimmer(prefix, command) {
  var slider = $(prefix + 'Slider');
  slider.addEventListener('input', function() {
    var value = parseInt(slider.value, 10);
    paintDimmer(prefix, value);
    sendThrottled(command, command + ':' + value);
  });
  paintDimmer(prefix, 0);
}

bindDimmer('pwm', 'pwm');
bindDimmer('dac', 'dac');

// ---------------------------------------------------------------------
// Interruptores de los 3 LEDs
// ---------------------------------------------------------------------
var switches = document.querySelectorAll('.switch input');
switches.forEach(function(box) {
  box.addEventListener('change', function() {
    var index = box.getAttribute('data-led');
    send('led:' + index + ':' + (box.checked ? 1 : 0));
  });
});

// ---------------------------------------------------------------------
// Estado enviado por el ESP32 (al conectar y cuando otro cliente cambia algo)
// Mantiene los controles iguales al estado real de los LEDs.
// ---------------------------------------------------------------------
function applyState(s) {
  // No se mueve un slider mientras la persona lo está arrastrando
  if (document.activeElement !== $('pwmSlider')) {
    $('pwmSlider').value = s.pwm;
    paintDimmer('pwm', s.pwm);
  }
  if (document.activeElement !== $('dacSlider')) {
    $('dacSlider').value = s.dac;
    paintDimmer('dac', s.dac);
  }
  switches.forEach(function(box, i) {
    box.checked = (s.leds[i] === 1);
  });
}

// Inicia la conexión cuando la página termina de cargar.
window.onload = connect;

// ===== Modo "Oiia" =====
// Al pulsar el botón: suena la canción, se reproduce un video, los colores de la
// página cambian al azar cada 150 ms y aparecen 12 gatos rebotando por la pantalla.
// Al pulsarlo de nuevo (o cuando termina la canción) todo se detiene y se restaura.

// ---------- Referencias a elementos del HTML ----------
const btnOiia = document.getElementById("btnOiia");         // botón que activa/desactiva el modo
const cancionOiia = document.getElementById("cancionOiia"); // <audio> con la canción
const videoOiia = document.getElementById("videoOiia");     // <video> que se muestra durante el modo
const zonaGatos = document.getElementById("zonaGatos");     // contenedor donde se agregan los gatos

// ---------- Estado ----------
let intervaloColores = null; // id del setInterval que cambia los colores
let animacionGatos = null;   // id del requestAnimationFrame que mueve los gatos
let gatos = [];              // lista de gatos activos: { elemento, x, y, velocidadX, velocidadY, rotacion }

// Imágenes que se usan para los gatos rebotando
const imagenesGato = [
    "img/miguelito/miguelito1.jpeg",
    "img/miguelito/miguelito2.jpeg",
    "img/miguelito/miguelito3.jpeg",
    "img/miguelito/miguelito4.jpeg",
    "img/miguelito/miguelito5.jpeg",
    "img/miguelito/miguelito6.jpeg",
    "img/miguelito/miguelito7.jpeg",
    "img/miguelito/miguelito8.jpeg",
    "img/miguelito/miguelito9.jpeg"
];

// Solo se asigna el evento si el botón existe en la página actual
if (btnOiia) {
    btnOiia.addEventListener("click", iniciarOiia);
}

// ---------- Iniciar / alternar el modo ----------
function iniciarOiia() {
    // Validación: sin audio o video no se puede continuar
    if (!cancionOiia || !videoOiia) {
        console.error("Falta el audio o el video de Oiia.");
        return;
    }

    // Si la canción ya está sonando, el clic funciona como "Detener"
    if (!cancionOiia.paused) {
        detenerOiia();
        return;
    }

    // Reinicia audio y video desde el principio
    cancionOiia.currentTime = 0;
    videoOiia.currentTime = 0;

    // Cadena de promesas: primero el audio, luego el video, y al final los efectos.
    // (play() puede ser rechazado por el navegador si no hubo interacción del usuario)
    cancionOiia
        .play()
        .then(() => {
            videoOiia.classList.add("activo"); // muestra el video (clase definida en CSS)

            return videoOiia.play();
        })
        .then(() => {
            btnOiia.textContent = "Detener Oiia"; // el botón ahora sirve para detener

            iniciarColoresOiia(); // efecto de colores
            crearGatos();         // crea los gatos
            moverGatos();         // arranca la animación
        })
        .catch((error) => {
            console.error("No se pudo iniciar Oiia:", error);
        });
}

// ---------- Efecto de colores aleatorios ----------
function iniciarColoresOiia() {
    clearInterval(intervaloColores); // evita intervalos duplicados

    document.body.classList.add("oiia"); // clase para estilos extra del modo

    // Cada 150 ms se asignan nuevos colores a los elementos principales
    intervaloColores = setInterval(() => {
        document.body.style.backgroundColor = colorAleatorio();
        document.body.style.color = colorAleatorio();

        const encabezado = document.querySelector(".encabezado");
        const pie = document.querySelector(".pie");

        // Estos elementos pueden no existir en todas las páginas
        if (encabezado) {
            encabezado.style.backgroundColor = colorAleatorio();
        }

        if (pie) {
            pie.style.backgroundColor = colorAleatorio();
        }

        // Todas las tarjetas (p. ej. las de la galería) también cambian de color
        document.querySelectorAll(".tarjeta").forEach((tarjeta) => {
            tarjeta.style.backgroundColor = colorAleatorio();
            tarjeta.style.color = colorAleatorio();
        });
    }, 150);
}

// Devuelve un color aleatorio con formato "rgb(r, g, b)"
function colorAleatorio() {
    const rojo = Math.floor(Math.random() * 256);  // 0 a 255
    const verde = Math.floor(Math.random() * 256);
    const azul = Math.floor(Math.random() * 256);

    return `rgb(${rojo}, ${verde}, ${azul})`;
}

// ---------- Creación de los gatos rebotando ----------
function crearGatos() {
    eliminarGatos(); // limpia cualquier gato anterior

    for (let i = 0; i < 12; i++) {
        const gato = document.createElement("img");

        gato.className = "gato-rebotando";
        // "%" hace que las imágenes se repitan cuando hay más gatos que fotos
        gato.src = imagenesGato[i % imagenesGato.length];
        gato.alt = "Miguelito rebotando";

        // Tamaño aleatorio: ancho entre 60 y 180 px, alto = 75% del ancho
        const ancho = Math.floor(Math.random() * 121) + 60;
        const alto = Math.floor(ancho * 0.75);

        gato.style.width = `${ancho}px`;
        gato.style.height = `${alto}px`;

        zonaGatos.appendChild(gato);

        // Se guarda el estado de cada gato para animarlo después
        gatos.push({
            elemento: gato,

            // Posición inicial aleatoria dentro de la ventana
            // (Math.max(1, ...) evita valores negativos si la ventana es muy pequeña)
            x: Math.random() *
                Math.max(1, window.innerWidth - ancho),

            y: Math.random() *
                Math.max(1, window.innerHeight - alto),

            // Velocidad entre 2 y 6 px por frame, con dirección (+/-) aleatoria
            velocidadX: (Math.random() * 4 + 2) *
                (Math.random() < 0.5 ? -1 : 1),

            velocidadY: (Math.random() * 4 + 2) *
                (Math.random() < 0.5 ? -1 : 1),

            // Ángulo inicial de rotación aleatorio
            rotacion: Math.random() * 360
        });
    }
}

// ---------- Animación (se ejecuta en cada frame) ----------
function moverGatos() {
    gatos.forEach((gato) => {
        // Avanza la posición y gira 2° por frame
        gato.x += gato.velocidadX;
        gato.y += gato.velocidadY;
        gato.rotacion += 2;

        const anchoGato = gato.elemento.offsetWidth;
        const altoGato = gato.elemento.offsetHeight;

        // Rebote horizontal: al tocar el borde izquierdo o derecho se invierte la velocidad
        if (gato.x <= 0 || gato.x + anchoGato >= window.innerWidth) {
            gato.velocidadX *= -1;
            // Se "encierra" la posición dentro de la ventana para que no se quede atorado fuera
            gato.x = Math.max(
                0,
                Math.min(gato.x, window.innerWidth - anchoGato)
            );
        }

        // Rebote vertical: igual, con los bordes superior e inferior
        if (gato.y <= 0 || gato.y + altoGato >= window.innerHeight) {
            gato.velocidadY *= -1;
            gato.y = Math.max(
                0,
                Math.min(gato.y, window.innerHeight - altoGato)
            );
        }

        // Aplica posición y rotación con CSS transform (más fluido que left/top)
        gato.elemento.style.transform =
            `translate(${gato.x}px, ${gato.y}px)
       rotate(${gato.rotacion}deg)`;
    });

    // Programa el siguiente frame (bucle de animación)
    animacionGatos = requestAnimationFrame(moverGatos);
}

// ---------- Limpieza de los gatos ----------
function eliminarGatos() {
    // Detiene el bucle de animación si está activo
    if (animacionGatos !== null) {
        cancelAnimationFrame(animacionGatos);
        animacionGatos = null;
    }

    gatos = []; // vacía la lista

    // Borra las imágenes del contenedor
    if (zonaGatos) {
        zonaGatos.innerHTML = "";
    }
}

// ---------- Detener el modo Oiia ----------
function detenerOiia() {
    // Detiene y reinicia la canción
    if (cancionOiia) {
        cancionOiia.pause();
        cancionOiia.currentTime = 0;
    }

    // Detiene, reinicia y oculta el video
    if (videoOiia) {
        videoOiia.pause();
        videoOiia.currentTime = 0;
        videoOiia.classList.remove("activo");
    }

    // Detiene el cambio de colores
    clearInterval(intervaloColores);
    intervaloColores = null;

    eliminarGatos();     // quita los gatos
    restaurarColores();  // devuelve los colores originales

    // El botón vuelve a su texto inicial
    if (btnOiia) {
        btnOiia.textContent = "Oiia";
    }
}

// ---------- Restaurar los colores originales ----------
// Asignar "" elimina el estilo en línea, de modo que vuelve a aplicarse el de styles.css
function restaurarColores() {
    document.body.classList.remove("oiia");

    document.body.style.backgroundColor = "";
    document.body.style.color = "";

    const encabezado = document.querySelector(".encabezado");
    const pie = document.querySelector(".pie");

    if (encabezado) {
        encabezado.style.backgroundColor = "";
    }

    if (pie) {
        pie.style.backgroundColor = "";
    }

    document.querySelectorAll(".tarjeta").forEach((tarjeta) => {
        tarjeta.style.backgroundColor = "";
        tarjeta.style.color = "";
    });
}

// Cuando la canción termina sola, se detiene todo el modo automáticamente
if (cancionOiia) {
    cancionOiia.addEventListener("ended", detenerOiia);
}

// Si se cambia el tamaño de la ventana, se reacomodan los gatos que hayan quedado
// fuera de los nuevos límites
window.addEventListener("resize", () => {
    gatos.forEach((gato) => {
        const anchoGato = gato.elemento.offsetWidth;
        const altoGato = gato.elemento.offsetHeight;

        gato.x = Math.max(
            0,
            Math.min(gato.x, window.innerWidth - anchoGato)
        );

        gato.y = Math.max(
            0,
            Math.min(gato.y, window.innerHeight - altoGato)
        );
    });
});

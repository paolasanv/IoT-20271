// ===== Imagen aleatoria + sonido al hacer clic =====
// Hay dos gatos en la página (#clickGato y #otroGato). Cada vez que se hace clic
// en uno, su imagen cambia a otra al azar de su lista y suena el audio asociado.

// Un único reproductor de audio compartido: así nunca suenan dos sonidos a la vez
const reproductor = new Audio();

// Detiene lo que esté sonando y reproduce el archivo de audio indicado
function reproducirSonido(ruta) {
    reproductor.pause();          // corta el sonido anterior
    reproductor.currentTime = 0;  // reinicia la posición
    reproductor.src = ruta;       // carga el nuevo sonido

    // play() devuelve una promesa; puede fallar (p. ej. si el navegador bloquea
    // el audio o el archivo no existe), por eso se captura el error
    reproductor.play().catch((error) => {
        console.log("Error al reproducir:", error);
    });
}

// Devuelve un índice aleatorio de la lista, distinto al actual
// (para que no salga la misma imagen dos veces seguidas)
function elegirElementoAleatorio(elementos, indiceActual) {
    let nuevoIndice;

    do {
        nuevoIndice = Math.floor(Math.random() * elementos.length);
        // Repite mientras salga el mismo índice, salvo que solo haya un elemento
        // (en ese caso se saldría en un bucle infinito)
    } while (nuevoIndice === indiceActual && elementos.length > 1);

    return nuevoIndice;
}

// ---------- Gato 1: Miguelito ----------
function miguelito() {
    // Imagen en la que se hace clic (definida en el HTML con id="clickGato")
    const imagen = document.getElementById("clickGato");

    // Lista de pares imagen/sonido (rutas relativas a index.html)
    const elementos = [
        { imagen: "img/miguelito/miguelito1.jpeg", sonido: "sonidos/miau1.mp3" },
        { imagen: "img/miguelito/miguelito2.jpeg", sonido: "sonidos/miau2.mp3" },
        { imagen: "img/miguelito/miguelito3.jpeg", sonido: "sonidos/gatito.mp3" },
        { imagen: "img/miguelito/miguelito4.jpeg", sonido: "sonidos/gatito.mp3" },
        { imagen: "img/miguelito/miguelito5.jpeg", sonido: "sonidos/miau3.mp3" },
        { imagen: "img/miguelito/miguelito6.jpeg", sonido: "sonidos/miau1.mp3" },
        { imagen: "img/miguelito/miguelito7.jpeg", sonido: "sonidos/miau3.mp3" },
        { imagen: "img/miguelito/miguelito8.jpeg", sonido: "sonidos/miau2.mp3" },
        { imagen: "img/miguelito/miguelito9.jpeg", sonido: "sonidos/miau1.mp3" }
    ];

    // Índice del elemento mostrado actualmente
    let indiceActual = 0;

    imagen.addEventListener("click", () => {
        // Elige un nuevo elemento al azar (distinto al actual)
        indiceActual = elegirElementoAleatorio(elementos, indiceActual);

        const elemento = elementos[indiceActual];

        imagen.src = elemento.imagen;       // cambia la imagen
        reproducirSonido(elemento.sonido);  // reproduce su sonido
    });
}

// ---------- Gato 2: Los Aristogatos ----------
// Funciona igual que miguelito(), pero con otra imagen (#otroGato) y otras listas
function aristogatos() {
    const imagen = document.getElementById("otroGato");

    const elementos = [
        { imagen: "img/aristogatos/luna0.jpeg", sonido: "sonidos/german cat.mp3" },
        { imagen: "img/aristogatos/michi0.jpeg", sonido: "sonidos/meow door.mp3" },
        { imagen: "img/aristogatos/michi1.jpeg", sonido: "sonidos/zoning out.mp3" },
        { imagen: "img/aristogatos/naranjo0.jpeg", sonido: "sonidos/maxwell.mp3" },
        { imagen: "img/aristogatos/naranjo1.jpeg", sonido: "sonidos/sus.mp3" }
    ];

    let indiceActual = 0;

    imagen.addEventListener("click", () => {
        indiceActual = elegirElementoAleatorio(elementos, indiceActual);

        const elemento = elementos[indiceActual];

        imagen.src = elemento.imagen;
        reproducirSonido(elemento.sonido);
    });
}

// Se activan ambos comportamientos al cargar el script
miguelito();
aristogatos();

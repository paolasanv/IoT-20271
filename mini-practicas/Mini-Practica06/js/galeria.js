// ===== Galería de imágenes =====
// Genera dinámicamente una tarjeta (<figure>) por cada imagen listada abajo
// y las inserta dentro del contenedor con id="galeria" de galeria.html.

// El navegador no puede leer el contenido de una carpeta,
// por eso se listan las carpetas y sus imágenes aquí.
// Para agregar fotos nuevas, solo añade el nombre del archivo a la lista.
const carpetas = [
	{
		nombre: "Lic. Miguelito",        // título que aparece debajo de cada foto
		ruta: "../img/miguelito/",       // carpeta de las imágenes (relativa a contenido/galeria.html)
		archivos: [                      // nombres de los archivos dentro de la carpeta
			"miguelito1.jpeg", "miguelito2.jpeg", "miguelito3.jpeg",
			"miguelito4.jpeg", "miguelito5.jpeg", "miguelito6.jpeg",
			"miguelito7.jpeg", "miguelito8.jpeg", "miguelito9.jpeg"
		]
	},
	{
		nombre: "Los Aristogatos",
		ruta: "../img/aristogatos/",
		archivos: [
			"luna0.jpeg", "michi0.jpeg", "michi1.jpeg",
			"naranjo0.jpeg", "naranjo1.jpeg"
		]
	}
];

// Construye la galería recorriendo todas las carpetas y todos sus archivos
function galeria() {
	// Contenedor donde se insertarán las tarjetas
	const contenedor = document.getElementById("galeria");

	carpetas.forEach(carpeta => {
		// "i" es el índice del archivo; se usa para numerar el texto alternativo
		carpeta.archivos.forEach((archivo, i) => {
			// Cada foto va dentro de un <figure> con la clase "tarjeta" (estilizada en styles.css)
			const tarjeta = document.createElement("figure");
			tarjeta.className = "tarjeta";

			// Se arma el HTML interno: imagen + pie de foto.
			// - width/height: reservan espacio y evitan saltos de diseño al cargar
			// - loading="lazy": la imagen se carga solo cuando está cerca de verse
			tarjeta.innerHTML = `
                <img
                    src="${carpeta.ruta}${archivo}"
                    alt="${carpeta.nombre} ${i + 1}"
                    width="480"
                    height="320"
                    loading="lazy"
                >
                <figcaption>${carpeta.nombre}</figcaption>
            `;

			// Se agrega la tarjeta a la página
			contenedor.appendChild(tarjeta);
		});
	});
}

// Se ejecuta al cargar el script (el script está al final del <body>,
// así que #galeria ya existe en ese momento)
galeria();

// Objet pour stocker l'état précédent des connexions
let previousState = {};

function updateConnexion() {
    fetch('./get_connexionIP.php')
        .then(response => response.json())
        .then(data => {
            console.log("Données reçues :", data); // DEBUG

            let currentState = {}; // Stocke l'état actuel
            let tomUsedIPs = {}; // Suivi des IPs déjà attribuées pour éviter les doublons
            let tomCount = { "Vert": 0, "Jaune": 0, "Noir": 0, "Bleu": 0 };

            // Réinitialiser les IP affichées
            document.querySelectorAll('.ip-text').forEach(span => {
                span.textContent = 'N/A';
            });

            data.forEach(entry => {
                let couleur = entry.couleur;
                let ip = entry.ip;
                let type = entry.source; // "BOM" ou "TOM"
                let isConnected = entry.connected === 1;

                console.log(`Vérification ${type} - Couleur: ${couleur}, IP: ${ip}, Connecté: ${isConnected}`);

                if (type === "BOM") {
                    let bomElements = document.querySelectorAll(`[id^="BOM-${couleur}-"]`); // Récupère tous les BOM de cette couleur

                    bomElements.forEach((bomElement, index) => {
                        let ipElement = document.getElementById(`BOM-IP-${couleur}-${index}`);

                        currentState[`BOM-${couleur}-${index}`] = isConnected;

                        if (isConnected) {
                            // Vérifier si l'état était différent avant d'ajouter l'effet
                            if (!previousState[`BOM-${couleur}-${index}`]) {
                                bomElement.classList.add('connecte');
                                bomElement.classList.remove('grise', 'deconnecte');
                            }
                            if (ipElement && ipElement.textContent !== ip) {
                                ipElement.textContent = ip;
                            }
                        }
                    });
                } else if (type === "TOM" && tomCount[couleur] < 10) {
                    let tomElements = document.querySelectorAll(`[id^="TOM-${couleur}-"]`);

                    // Vérifier qu'on n'a pas déjà attribué cette IP
                    if (!tomUsedIPs[ip]) {
                        for (let i = 0; i < tomElements.length; i++) {
                            let tomElement = tomElements[i];
                            let ipElement = document.getElementById(`TOM-IP-${couleur}-${i}`);
                            let key = `TOM-${couleur}-${i}`;

                            // Vérifier si ce TOM n'est pas déjà pris
                            if (!currentState[key]) {
                                currentState[key] = isConnected;

                                if (isConnected) {
                                    if (!previousState[key]) {
                                        tomElement.classList.add('connecte');
                                        tomElement.classList.remove('grise', 'deconnecte');
                                    }
                                    if (ipElement && ipElement.textContent !== ip) {
                                        ipElement.textContent = ip;
                                    }

                                    // Marquer cette IP comme utilisée
                                    tomUsedIPs[ip] = true;
                                    break; // Sortir de la boucle pour ne pas attribuer la même IP à plusieurs TOM
                                }
                            }
                        }
                    }
                }
            });

            // Gestion des déconnexions
            Object.keys(previousState).forEach(id => {
                if (previousState[id] && !currentState[id]) {
                    let element = document.getElementById(id);
                    if (element) {
                        element.classList.add('deconnecte');
                        element.classList.remove('connecte');

                        // Après 5 secondes, le remet en gris
                        setTimeout(() => {
                            element.classList.add('grise');
                            element.classList.remove('deconnecte');
                        }, 2000);
                    }
                }
            });

            // Mettre à jour l'état précédent
            previousState = currentState;
        })
        .catch(error => console.error("Erreur lors de la récupération des connexions:", error));
}

// Rafraîchir les données toutes les 2.5 secondes
setInterval(updateConnexion, 2500);

// Lancer une mise à jour immédiate au chargement
updateConnexion();

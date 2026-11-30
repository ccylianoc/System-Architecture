# Opdracht 2 NSL: Docker

Verschil tussen Dockerfile, image en container.

## Wat is Docker?

Docker draait software in **containers**. Een container heeft alles wat het programma nodig heeft en is afgeschermd van de rest van je pc, dus het werkt overal hetzelfde.

## Dockerfile

Tekstbestand met de **stappen** om een image te bouwen. Een soort recept.

```dockerfile
FROM nginx
COPY index.html /usr/share/nginx/html/index.html
```

- `FROM nginx` → begin met het nginx image van Docker Hub
- `COPY ...` → zet mijn eigen `index.html` in de map waar nginx z'n website uit haalt

## Image

Het **resultaat** van de Dockerfile: een vast pakket (blauwdruk) dat niet meer verandert.

- Zelf bouwen: `docker build -t mijn-site .`
- Of kant-en-klaar downloaden van **Docker Hub**, bijv. `nginx` of `mysql`

## Container

Een image dat **draait**.

- Starten: `docker run -d -p 8080:80 mijn-site` → site op `localhost:8080`
  - `-d` → draait op de achtergrond
  - `-p 8080:80` → poort 8080 van mijn pc gaat naar poort 80 in de container (port forwarding)
- Kijken wat draait: `docker ps`
- Van 1 image kan je meerdere containers starten
- Container weg ≠ image weg, het image blijft gewoon bestaan

## Samenvatting

```
Dockerfile  --(docker build)-->  image  --(docker run)-->  container
```

| Docker     | Vergelijking met C++      |
| ---------- | ------------------------- |
| Dockerfile | broncode van een class    |
| Image      | de class (blauwdruk)      |
| Container  | object van die class      |

## Docker Compose

Met `docker-compose.yml` start je meerdere containers tegelijk.

- `image: nginx` → gebruikt een kant-en-klaar image
- `build: .` → bouwt eerst zelf een image uit de Dockerfile in deze map

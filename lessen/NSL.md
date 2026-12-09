# System Architecture

## **NSL les 1: Recap netwerken jaar 1**

Leerdoel bij deze les:

- op een veilige manier werken met virtuele systemen en netwerken

### Planning aankomende periode:

* Week 1 : Herhaling van de highlights netwerken- en securityonderwerpen jaar 1
* Week 2 : Netwerksegmentatie : Subnetten, VLAN’s en fysieke scheiding
* Week 3 : Cloud computing en vooruitblik Opdracht 1
* Week 4 : Security : encryptie (Opdracht 1 open)
* Week 5 : VPN, Firewalls
* Week 6 : IoT-hardware, LoRa(WAN) en Wifi (Opdracht 2 open)
* Week 7 : Nog meer security
* Week 8 : Toetsweek

### Netwerken: terminologie

- IP en de 3-way handshake
- TCP/UDP
- ARP
- MAC
- DHCP
- NMAP
- Poorten en Port farwarding
- Firewall
- DNS
- HTTP(S) : GET, POST, etc
- Protocal/ Framawork/ Service

### Identificeren van een device op het netwerken

- IP address: IP = Internet protocol
- Private (10, 172, 192)

#### Subnetten

**Subnetten is het opdelen van een groter netwerk inn kleinere meer beheersbare subnetwerken.**

notatie: /x

/24 -> de eerste 24 bits staan vast (vanaf links)

dus 32 - 24 = 8 bits

8 bits (0 - 255) = 256 mogelijkheden voor de ***host***

**Waarom?**

* Efficientie
* Betere prestatie
* Beveiliging
* Organisatie structureren

#### OSI model

| OSI Model          | Omschrijving                                                                            | TCP/IP Model        | Omschrijving | TCP/IP Protocol Suite                   |
| ------------------ | --------------------------------------------------------------------------------------- | ------------------- | ------------ | --------------------------------------- |
| Application Layer  | De interface naar gebruiker of software.<br />Protocollen zoals: HTTP, SMP etc.         | Application Layer   |              | HTTP, SMTP, telnet, FTP, DNS, RIP, SNMP |
| Presentation Layer | Zet data om in een bruikbaar formaat.<br />Vertalen, codernig, compressie en encryptie. |                     |              |                                         |
| Session Layer      | Start, beheert en beeindigt sessies/ verbindingen tussen applicaties.                   |                     |              |                                         |
| Transport Layer    | Zorgt voor end to end communicatie.                                                     | Transport Layer     |              | TCP, UDP                                |
| Network Layer      | Verzorgt adressering en routering.                                                      | Internet Layer      |              | ARP, IP, IGMP, ICMP                     |
| Data Link Layer    | Regelt communicatie tussen andere aparaten op het zelfde netwerk.                       | Network Acces Layer |              | Ethernet, Token Ring, ATM, Frame Relay  |
| Physical Layer     | De daadwerkelijke hardware waar je mee werkt en interact.                               |                     |              |                                         |

#### Terminologie:

Protocol:

- Een protocol is een set **afspraken** die bepaalt hoe apparaten of programma's **gegevens** met elkaar uitwisselen en interpreteren.

Framework:

- Een framework is een vooraf gebouwde **structuur** van code, regels en hulpmiddelen waarop ontwikkelaars hun eigen **software** kunne **bouwen**.

Service:

- Een service is een zelfstandig onderdeel of **dienst** die een specifieke **functionaliteit** levert en die via een vaste interface kan worden **aangeroepen**.

#### TCP/IP 3 way

Apparaat 1 vraagt verbinding aan een port op apparaat 2 ( SYN ).

Apparaat 2 zegt ja en vraagt zelf ook verbinding ( SYN/ACK ).

Apparaat 1 bevestigt, nu staat de verbinding ( ACK ).

**Nmap SYN scan:** apparaat 1 stuurt na de SYN/ACK een RST in plaats van ACK. De verbinding wordt dus nooit afgemaakt, maar je weet wel dat de port open is.

#### ARP

- Address Resolution Protocol zorgt er voor dat apparaten zichzelf kunnen identificeren op een netwerk

Request: vraagt wie IP x.x.x.x heeft

Reply: geeft aan dat hij IP x.x.x.x heeft en MAC address x.x.x.x.x.x

#### DHCP

Dynamic Host Configuration Protocol

Een apparaat vraagt aan de DHCP server of hij een IP mag als hij deze niet automatisch heeft ontvangen

Stappen (DORA![1795427284140](image/NSL/1795427284140.webp)):

- Discover
- Offer
- Request
- ACK

#### Port forwarding

- Configuratie op een router
- Port forward zorgt ervoor dat jij een port op een prive apparaat open zet naar de buitenwereld
- Denk bij port forwarding aan minecraft (19132 Bedrock of 25565 Java)

#### HTTP Methods

- GET
- POST
- PUT
- DELETE
- ...PATCH

Wat kan een GET:

Het blijft in je browser history, kan gebookmarked worden, gecached worden. Het heeft een lengte restrictie dus je kan niet oneindig lange dingen ophalen.

Wat kan een POST:

Het kan niet gebookmarked worden. Geen restrictie aan lengte, data wordt niet gecached en deze request blijft niet in je browser geschiedenis.

#### Cookies en sessie

Je cookie en sessie slaan data op zoals je Username, data dat je cookie is aangemaakt, laattste keer dat je hem hebt gebruikt. Cookies worden gebruikt om persoonlijke dingen op te slaan dus helpen ook met zoek algoritmes op bepaalde websites en advertensies.

#### SQL

```SQL
 SELECT id FROM users WHERE username = '' OR 1=1;`;
```

##### Blind SQLi

SQL injectie is zonder de behulpzame foutmeldingen, dus veel trial en error.

#### Stored / Reflected XSS

**Reflected**

- Ingevoerde code wordt uitgevoerd, maar dit verdwijnt als je de pagina reload
- Andere gebruikers hebben er geen last van
- input fields die user input in de URL parameters stoppen

**Stored**

- Ingevoerde code wordt opgeslagen
- Bijv. in de database of commentaarveld op een pagina
- Andere gebruikers kunnen er last van hebben

## NSL les 2:

### VLAN & Subnets

- VLAN is binnen in een Local Area Network dus op basis van MAC-address
- Subnets en subnetten is voor Wide Area Network dus op basis van ip-address (Notatie /24 bv). Een subnet kan ook lokaal werken, maar het kan dus meer.
- Vlan werkt met tags en daar staat een VLAN-ID op. Hiermee kan je dus kenmerken wie wie is op een netwerk en hiermee kan je dus data naar de juiste plek sturen.

Als je maar 1 VLAN hebt dan krijg je een untagged VLAN want er is maar een enkele VLAN binnen je netwerk. Maar hoe weet je dan toch dat het VLAN verkeer is? Dat weten de fysieke porten van de switch. Je configureerd dus in de switch welke porten naar welke andere porten gaan.

## NSL les 3: Cloud computing

### Wat houd cloud computing in?

- Virtualisatie
- Soorten cloud computing
- it is ~~not~~ someone elses computer

Cloud computing is *on-demand* availability of computer systems resources, especially *data storage* and *computing power*, without direct avtive management.

- Schaalbaarheid
- Cost-efficiency

N.B : AI valt ook onder could computing

### Waarom is cloud computing meer dan iemand anders zijn computer?

Het maken, onderhouden en betalen van een cloud platform (of  platform in een datacenter) kost $$. Investeringen (CAPEX) en operationele kosten (OPEX) zijn simpelweg van belang.

CAPEX: capital expense, kosten om dingen te krijgen  
ODEX: operational expense, kosten om dingen te draaien

Schaalbaarheid en cost-efficiency zijn key.

### Kenmerken cloudcomputing

#### Virtualisatie

Wat ji afneemt is weliswaar virtueel en schaalbaar, maar het draait ergens op een echte server.

Wat bedoel je eigenlijk met schaalbaar?

- Schaalbaar in opslag (meer data)
- Schaalbaar in CPU, Software, snelheid, etc.

Ur wish is my command, zolang er betaald wordt.

### Soorten cloud computing

Private (Hosted) Cloud:

- Je eigen data center die je aanbied on demand.
- Of je eigen data center door een ander data center.

Public Cloud:

- Je neemt diensten af van derden, om daarmee je services te exploiteren.

Hybrid Cloud:

- Je neemt diensten af van derden en sources die afhankelijk van je wensen lokaal in je eigen datacenter *of*  in het datacenter van derden.

### Private Cloud

| Voordelen                                   | Nadelen                             |
| ------------------------------------------- | ----------------------------------- |
| Je weet waar de processen zich bevinden     | Je hebt nog steeds een investering. |
| Juridische problemen kunnen afgedekt worden | Schaalbaarheid is beperkt           |
| Security op een hoger niveau                |                                     |

### Public Cloud

| Voordelen                                        | Nadelen                                                     |
| ------------------------------------------------ | ----------------------------------------------------------- |
| Geen investering qua hardware                    | Je weet minder goed waar de data en processen zich bevinden |
| Sneller mee kunnen gaan met ontwikkelen          | Mogelijk juridische proplemen: SLA, data                    |
| Sneller uit kunnen rollen vanwege schaalbaarheid |                                                             |

### Infrastructure/Program/Software as a Service

IaaS: levert de infrastructuur zodat je kan programmeren:

- VM's & Netwerken

PaaS: levert programma's waar je tegen aan kan programmeren:

- WebApps, MQTT, Face Rec. , S3

FaaS*: levert functies waar je tegen aan kan programmeren:

- kon geen goed voorbeeld vinden

SaaS: levert een website (Software) waar ik gebruik van kan maken

- Google Classroom, Dropbox

\*stond niet op de slide maar wel in de pizza as a service slide dus apart opgezocht

## car analogy

IaaS: owning a car, but not building it or the roads
PaaS: leasing a car, you can use it but someone else manages it
FaaS: taking an uber, the car is not yours but it can bring you somewhere
SaaS: taking a bus, standard schedule get on or off when you need

### Pizza as a service

left to right ease of use
![pizza_as_a_service](image/NSL/pizza_as_a_service.png)

### Overwegingen bij keuze platform

- Snelheid (netwerk/ schijven)
- Keuzevrijheid OS/ Software en de Versies ervan
- Opslagruimte
- Waar staat de fysieke machine?
  - Avg
  - tijdsverschil bij down / SLA problemen (helpdesk)
  - Taal

## Changelog

| Versie | Datum    | Change                           |
| ------ | -------- | -------------------------------- |
| 1.0    | 23/11/26 | + NSL.md aangemaakt<br />+ Les 1 |
| 1.1    | 25/11/26 | changelog aangemaakt             |
| 1.2    | 30/11/26 | + Les 2                          |
| 1.3    | 7/11/26  | + Les 3                          |

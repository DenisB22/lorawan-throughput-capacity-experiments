# ChirpStack network server setup

This folder contains the local ChirpStack Docker setup used for the thesis experiments.

## Source

The `chirpstack-docker` folder was cloned from the official ChirpStack Docker example repository:

```text
https://github.com/chirpstack/chirpstack-docker
```

## Local services

- ChirpStack UI: `http://localhost:8080`
- ChirpStack REST API: `http://localhost:8090`
- MQTT broker: `localhost:1883`
- Semtech UDP Packet Forwarder input: UDP `1700`
- Basics Station input: TCP `3001`

## Current LAN target for MikroTik gateway

The PC LAN address detected during setup was:

```text
192.168.10.143
```

The MikroTik gateway should send Semtech UDP packet forwarder traffic to:

```text
192.168.10.143:1700
```

## Docker commands

Run from:

```text
08-network-server/chirpstack-docker
```

Start:

```powershell
$env:DOCKER_CONFIG = 'C:\Users\PC\Desktop\Work\Masters_thesis\.tmp\docker-config'
docker compose up -d
```

Status:

```powershell
$env:DOCKER_CONFIG = 'C:\Users\PC\Desktop\Work\Masters_thesis\.tmp\docker-config'
docker compose ps
```

Logs:

```powershell
$env:DOCKER_CONFIG = 'C:\Users\PC\Desktop\Work\Masters_thesis\.tmp\docker-config'
docker compose logs --tail=100 chirpstack
```

Stop:

```powershell
$env:DOCKER_CONFIG = 'C:\Users\PC\Desktop\Work\Masters_thesis\.tmp\docker-config'
docker compose stop
```

## Notes

- The default ChirpStack Docker setup is configured for EU868 on the UDP Gateway Bridge.
- WireGuard was found to add a competing route for `192.168.10.0/24`. Disable it during MikroTik gateway configuration if LAN devices are unreachable.


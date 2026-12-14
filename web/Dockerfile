FROM node:22-alpine AS ui
WORKDIR /ui
COPY ui/package*.json ./
RUN npm ci
COPY ui/ ./
RUN npm run build

FROM golang:1.26-alpine AS build
WORKDIR /src
COPY go.mod go.sum ./
RUN go mod download
COPY . .
COPY --from=ui /ui/dist ./ui/dist
RUN CGO_ENABLED=0 go build -trimpath -o /openmat ./cmd/openmat

FROM alpine:3.23
RUN apk add --no-cache ca-certificates
COPY --from=build /openmat /usr/local/bin/openmat
USER 65532:65532
CMD ["openmat", "serve"]

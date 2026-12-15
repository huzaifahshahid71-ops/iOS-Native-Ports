FROM python:3.13-slim
# Node.js runs Map Studio's MCP server for agents (/mcp, server/mcp made by tools/mapstudio/build.js)
RUN apt-get update && apt-get install -y --no-install-recommends nodejs && rm -rf /var/lib/apt/lists/*
RUN pip install --no-cache-dir aiohttp==3.14.5 \
 && useradd --system --uid 10001 --no-create-home relay \
 && mkdir /data && chown relay /data
COPY relay.py mapcheck.py /app/
COPY static /app/static
COPY mcp /app/mcp
USER relay
ENV PYTHONUNBUFFERED=1 PORT=8080 DATA_DIR=/data
EXPOSE 8080
CMD ["python", "/app/relay.py"]

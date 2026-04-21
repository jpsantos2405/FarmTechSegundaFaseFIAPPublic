
library(jsonlite)
library(ggplot2)
library(dplyr)


ler_json_seguro <- function(caminho) {
  repeat {
    tryCatch({
      dados <- fromJSON(caminho)
      return(dados)
    }, error = function(e) {
      cat("⏳ Aguardando arquivo válido...\n")
      Sys.sleep(1)
    })
  }
}

dados <- ler_json_seguro("dados.json")

cat("✔ JSON carregado com sucesso\n")
print(dados)


dados <- as.data.frame(dados)

# Criar índice de tempo

dados$tempo <- 1:nrow(dados)



cat("\n===== ESTATÍSTICAS =====\n")

cat("Média umidade:", mean(dados$umidade), "\n")
cat("Média pH:", mean(dados$ph), "\n")



# Umidade

ggplot(dados, aes(x = tempo, y = umidade)) +
  geom_line() +
  ggtitle("Umidade ao longo do tempo")

# pH

ggplot(dados, aes(x = tempo, y = ph)) +
  geom_line() +
  ggtitle("pH ao longo do tempo")


cat("\n✔ Análise finalizada\n")



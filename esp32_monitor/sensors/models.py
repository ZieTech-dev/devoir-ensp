from django.db import models

class SensorData(models.Model):
    temperature = models.FloatField(help_text="Température en degrés Celsius")
    humidity = models.FloatField(help_text="Humidité en pourcentage")
    timestamp = models.DateTimeField(auto_now_add=True, help_text="Date et heure de la mesure")
    
    class Meta:
        ordering = ['-timestamp']  # Trier par date décroissante
        verbose_name = "Donnée du capteur"
        verbose_name_plural = "Données des capteurs"
    
    def __str__(self):
        return f"Temp: {self.temperature}°C, Humidité: {self.humidity}% - {self.timestamp}"


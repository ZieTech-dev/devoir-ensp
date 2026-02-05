#!/usr/bin/env python3
"""
Script pour générer des données de test pour le monitoring ESP32
"""
import os
import django
import random
from datetime import datetime, timedelta

# Configuration Django
os.environ.setdefault('DJANGO_SETTINGS_MODULE', 'esp32_monitor.settings')
django.setup()

from sensors.models import SensorData

def generate_test_data():
    """Génère 50 mesures de test sur les 2 dernières heures"""
    
    print("🔄 Génération de données de test...")
    
    # Supprimer les anciennes données de test
    SensorData.objects.all().delete()
    print("✓ Anciennes données supprimées")
    
    now = datetime.now()
    
    # Générer 50 points de données sur 2 heures
    for i in range(50):
        # Température entre 20 et 30°C avec variation sinusoïdale
        temperature = 25 + 3 * random.random() + 2 * (i % 10) / 10
        
        # Humidité entre 40 et 70% avec variation
        humidity = 55 + 10 * random.random() + 5 * (i % 8) / 8
        
        # Créer l'entrée (Django ajoutera automatiquement le timestamp)
        SensorData.objects.create(
            temperature=round(temperature, 1),
            humidity=round(humidity, 1)
        )
    
    print(f"✓ {SensorData.objects.count()} mesures générées")
    
    # Afficher les dernières mesures
    latest = SensorData.objects.all()[:5]
    print("\n📊 Dernières mesures générées:")
    for data in latest:
        print(f"  - {data.timestamp.strftime('%H:%M:%S')}: {data.temperature}°C, {data.humidity}%")
    
    print("\n✅ Données de test créées avec succès!")
    print("🌐 Vous pouvez maintenant ouvrir http://localhost:8000 pour voir le dashboard")

if __name__ == '__main__':
    generate_test_data()

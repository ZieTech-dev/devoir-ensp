from django.shortcuts import render
from rest_framework import viewsets, status
from rest_framework.decorators import api_view
from rest_framework.response import Response
from .models import SensorData
from .serializers import SensorDataSerializer
from datetime import timedelta
from django.utils import timezone

class SensorDataViewSet(viewsets.ModelViewSet):
    """
    API ViewSet pour gérer les données des capteurs
    """
    queryset = SensorData.objects.all()
    serializer_class = SensorDataSerializer

@api_view(['POST'])
def receive_sensor_data(request):
    """
    Endpoint pour recevoir les données de l'ESP32
    """
    serializer = SensorDataSerializer(data=request.data)
    if serializer.is_valid():
        serializer.save()
        return Response({
            'status': 'success',
            'message': 'Données enregistrées avec succès',
            'data': serializer.data
        }, status=status.HTTP_201_CREATED)
    return Response({
        'status': 'error',
        'errors': serializer.errors
    }, status=status.HTTP_400_BAD_REQUEST)

@api_view(['GET'])
def get_recent_data(request):
    """
    Récupère les données des dernières 24 heures pour les graphiques
    """
    hours = int(request.GET.get('hours', 24))
    time_threshold = timezone.now() - timedelta(hours=hours)
    data = SensorData.objects.filter(timestamp__gte=time_threshold)
    serializer = SensorDataSerializer(data, many=True)
    return Response(serializer.data)

def dashboard(request):
    """
    Page web pour afficher les graphiques
    """
    latest_data = SensorData.objects.first()
    context = {
        'latest_data': latest_data
    }
    return render(request, 'sensors/dashboard.html', context)


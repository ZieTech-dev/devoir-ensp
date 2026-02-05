from django.urls import path, include
from rest_framework.routers import DefaultRouter
from . import views

router = DefaultRouter()
router.register(r'data', views.SensorDataViewSet, basename='sensordata')

app_name = 'sensors'

urlpatterns = [
    path('', views.dashboard, name='dashboard'),
    path('api/', include(router.urls)),
    path('api/receive/', views.receive_sensor_data, name='receive'),
    path('api/recent/', views.get_recent_data, name='recent'),
]

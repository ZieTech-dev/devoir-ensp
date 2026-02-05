from django.contrib import admin
from .models import SensorData

@admin.register(SensorData)
class SensorDataAdmin(admin.ModelAdmin):
    list_display = ['timestamp', 'temperature', 'humidity']
    list_filter = ['timestamp']
    search_fields = ['temperature', 'humidity']
    ordering = ['-timestamp']
    readonly_fields = ['timestamp']
    
    def has_add_permission(self, request):
        # Empêcher l'ajout manuel depuis l'admin
        return False


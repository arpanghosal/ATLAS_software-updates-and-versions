import re

def parse_lhe_event(event_lines):
    """Parses a single LHE event block."""
    event_info = {}
    particles = []

    # First line is the event header
    header_parts = event_lines[0].strip().split()
    event_info['n_particles'] = int(header_parts[0])
    event_info['process_id'] = int(header_parts[1])
    event_info['event_weight'] = float(header_parts[2])
    # Add other header fields if needed

    # Subsequent lines are particles
    for line in event_lines[1:]:
        parts = line.strip().split()
        if len(parts) == 13: # Ensure it's a full particle line
            particle = {
                'pdg_id': int(parts[0]),
                'status': int(parts[1]),
                'mother1': int(parts[2]),
                'mother2': int(parts[3]),
                'color1': int(parts[4]),
                'color2': int(parts[5]),
                'px': float(parts[6]),
                'py': float(parts[7]),
                'pz': float(parts[8]),
                'energy': float(parts[9]),
                'mass': float(parts[10]),
                'vtx_x': float(parts[11]),
                'vtx_y': float(parts[12]),
                # vtx_z is often not present or just 0.0,
                # but based on your example, it seems to be the last field.
                # Let's adjust if your file truly has 13 fields.
                # The LHEF spec usually has 12 (no vtx_z in general particle line)
                # but some generators extend it.
                # For safety, let's parse the last 3 as vtx_x, y, z if available.
            }
            particles.append(particle)
    event_info['particles'] = particles
    return event_info

def analyze_lhe_file(filepath):
    """Reads an LHE file and analyzes events."""
    gluon_initiated_events = []
    total_events = 0
    
    with open(filepath, 'r') as f:
        event_block_lines = []
        in_event_block = False
        
        for line in f:
            if "<event>" in line:
                in_event_block = True
                event_block_lines = [] # Reset for a new event
                continue # Skip the <event> tag line itself

            if "</event>" in line:
                in_event_block = False
                if event_block_lines: # Process the event if lines were collected
                    total_events += 1
                    event = parse_lhe_event(event_block_lines)
                    
                    is_gluon_initiated = False
                    initial_partons = [p for p in event['particles'] if p['status'] == -1]
                    
                    if len(initial_partons) >= 2: # Expecting two initial partons for pp collision
                        # Check if BOTH initial partons are gluons (PDG ID 21)
                        if initial_partons[0]['pdg_id'] == 21 and initial_partons[1]['pdg_id'] == 21:
                            is_gluon_initiated = True
                            
                        # You might also want to check for events with *at least one* gluon.
                        # If so, uncomment this and comment out the previous if block:
                        # if any(p['pdg_id'] == 21 for p in initial_partons):
                        #     is_gluon_initiated = True
                    
                    if is_gluon_initiated:
                        gluon_initiated_events.append(event)
                continue # Skip the </event> tag line itself
            
            if in_event_block:
                event_block_lines.append(line)
                
    return total_events, gluon_initiated_events

# --- Usage Example ---
file_path = 'tmp_LHE_events.events'
total_events_found, gluon_events = analyze_lhe_file(file_path)

print(f"Total events found in file: {total_events_found}")
print(f"Number of gluon-gluon initiated events (PDG ID 21): {len(gluon_events)}")

if gluon_events:
    print("\n--- Details for the first gluon-gluon initiated event ---")
    first_gluon_event = gluon_events[0]
    for particle in first_gluon_event['particles']:
        print(f"  PDG ID: {particle['pdg_id']}, Status: {particle['status']}, Px: {particle['px']:.2f}, Py: {particle['py']:.2f}, Pz: {particle['pz']:.2f}, Energy: {particle['energy']:.2f}, Mass: {particle['mass']:.2f}")

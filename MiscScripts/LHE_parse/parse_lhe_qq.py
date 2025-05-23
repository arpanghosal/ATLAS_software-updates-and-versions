import re
# Remove: import gzip # No longer needed

def is_quark(pdg_id):
    """Checks if a PDG ID corresponds to a quark (u, d, s, c, b, t)."""
    return 1 <= abs(pdg_id) <= 6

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
            }
            particles.append(particle)
    event_info['particles'] = particles
    return event_info

def analyze_lhe_file(filepath):
    """Reads an LHE file (plain text) and analyzes events by initial state."""
    
    total_events = 0
    gg_initiated_events = []
    qq_initiated_events = [] # Includes qq, qbarqbar, qqbar combinations
    qg_initiated_events = [] # Includes qg and qbarg combinations
    other_initiated_events = []
    
    # CHANGE IS HERE: Use standard open() for text files
    with open(filepath, 'r') as f: # Changed from gzip.open(filepath, 'rt')
        event_block_lines = []
        in_event_block = False
        
        for line in f:
            # LHEF files can have a header block before the first <event>
            # We need to ensure we only start processing lines for events
            if "<event>" in line:
                in_event_block = True
                event_block_lines = [] # Reset for a new event
                continue # Skip the <event> tag line itself

            if "</event>" in line:
                in_event_block = False
                if event_block_lines:
                    total_events += 1
                    event = parse_lhe_event(event_block_lines)
                    
                    initial_partons = [p for p in event['particles'] if p['status'] == -1]
                    
                    if len(initial_partons) == 2: # We expect exactly two initial partons for pp collisions
                        id1 = initial_partons[0]['pdg_id']
                        id2 = initial_partons[1]['pdg_id']
                        
                        is_gluon1 = (id1 == 21)
                        is_gluon2 = (id2 == 21)
                        is_quark1 = is_quark(id1)
                        is_quark2 = is_quark(id2)
                        
                        if is_gluon1 and is_gluon2:
                            gg_initiated_events.append(event)
                        elif is_quark1 and is_quark2:
                            qq_initiated_events.append(event)
                        elif (is_quark1 and is_gluon2) or (is_gluon1 and is_quark2):
                            qg_initiated_events.append(event)
                        else:
                            other_initiated_events.append(event)
                    else:
                        # This handles cases where there might not be exactly 2 initial partons,
                        # which could happen with certain MadGraph configurations or specific event types.
                        # It's good to log this but classify as 'other' for now.
                        # print(f"Warning: Event {total_events} did not have exactly 2 initial partons. Skipping specific classification.")
                        other_initiated_events.append(event) 
                        
                continue # Skip the </event> tag line itself
            
            # This handles the initial header block before any <event> tag
            if not in_event_block and not line.strip(): # Skip blank lines in header
                continue
            if not in_event_block and not line.strip().startswith('<'): # Skip non-event lines in header
                continue

            if in_event_block:
                event_block_lines.append(line)

        # Handle the very last event if the file ends without a final </event> tag
        # This is a common situation for truncated or simple LHE files.
        if in_event_block and event_block_lines:
            total_events += 1
            event = parse_lhe_event(event_block_lines)
            initial_partons = [p for p in event['particles'] if p['status'] == -1]
            if len(initial_partons) == 2:
                id1 = initial_partons[0]['pdg_id']
                id2 = initial_partons[1]['pdg_id']
                is_gluon1 = (id1 == 21)
                is_gluon2 = (id2 == 21)
                is_quark1 = is_quark(id1)
                is_quark2 = is_quark(id2)
                if is_gluon1 and is_gluon2:
                    gg_initiated_events.append(event)
                elif is_quark1 and is_quark2:
                    qq_initiated_events.append(event)
                elif (is_quark1 and is_gluon2) or (is_gluon1 and is_quark2):
                    qg_initiated_events.append(event)
                else:
                    other_initiated_events.append(event)
            else:
                other_initiated_events.append(event)
                
    return total_events, gg_initiated_events, qq_initiated_events, qg_initiated_events, other_initiated_events

# --- Usage Example ---
file_path = 'tmp_LHE_events.events' 
total_events_found, gg_events, qq_events, qg_events, other_events = analyze_lhe_file(file_path)

print(f"Total events found in file: {total_events_found}")
print(f"Number of gluon-gluon (gg) initiated events: {len(gg_events)}")
print(f"Number of quark-quark/antiquark (qq/qqbar) initiated events: {len(qq_events)}")
print(f"Number of quark-gluon (qg) initiated events: {len(qg_events)}")
print(f"Number of other/unclassified events: {len(other_events)}")

# Optional: Print details for one event of each type (if available)
if gg_events:
    print("\n--- First gg-initiated event ---")
    for p in gg_events[0]['particles']:
        print(f"  PDG ID: {p['pdg_id']}, Status: {p['status']}, Pz: {p['pz']:.2f}")

if qq_events:
    print("\n--- First qq/qqbar-initiated event ---")
    for p in qq_events[0]['particles']:
        print(f"  PDG ID: {p['pdg_id']}, Status: {p['status']}, Pz: {p['pz']:.2f}")

if qg_events:
    print("\n--- First qg-initiated event ---")
    for p in qg_events[0]['particles']:
        print(f"  PDG ID: {p['pdg_id']}, Status: {p['status']}, Pz: {p['pz']:.2f}")

